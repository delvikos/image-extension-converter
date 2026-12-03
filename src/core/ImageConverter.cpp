#include "ImageConverter.hpp"

#include <algorithm>
#include <cctype>
#include <array>
#include <fstream>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include <core/vendor/stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <core/vendor/stb_image_write.h>
//#define JEBP_IMPLEMENTATION
//#include <core/vendor/jebp.h>
#include <src/webp/decode.h>

namespace imgexc
{
	enum FORMAT : int
	{
		JPG = 0, PNG, TGA, BMP, PSD, GIF, PIC, HDR, PNM, WEBP,
		AMOUNT
	};

	enum FORMAT_SUPPORT : int
	{
		None = 0b00, R = 0b01, W = 0b10, RW = R | W
	};

	using HeaderPtr = const unsigned char*;

	// Magic bytes tests
	static bool MagicJPG(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 3 && h[0] == 0xFF && h[1] == 0xD8 && h[2] == 0xFF;
	}
	static bool MagicPNG(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 8 && !std::memcmp(h, "\x89\x50\x4E\x47\x0D\x0A\x1A\x0A", 8);
	}
	static bool MagicGIF(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 6 && !std::memcmp(h, "GIF8", 4) && (h[4] == '7' || h[4] == '9') && h[5] == 'a';
	}
	static bool MagicPSD(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 4 && !std::memcmp(h, "8BPS", 4);
	}
	static bool MagicPIC(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 92 && !std::memcmp(h, "\x53\x80\xF6\x34", 4) && !std::memcmp(h + 88, "PICT", 4);
	}
	static bool MagicPNM(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 2 && h[0] == 'P' && (h[1] == '5' || h[1] == '6');
	}
	static bool MagicWEBP(HeaderPtr h, std::streamsize n) noexcept {
		return n >= 16 && !std::memcmp(h, "RIFF", 4) && !std::memcmp(h + 8, "WEBP", 4) && (!std::memcmp(h + 12, "VP8 ", 4) || !std::memcmp(h + 12, "VP8L", 4) || !std::memcmp(h + 12, "VP8X", 4));
	}
	static bool MagicBMP(HeaderPtr h, std::streamsize n) noexcept
	{
		if (n < 18 || h[0] != 'B' || h[1] != 'M') return false;
		const int dib = h[14] | (h[15] << 8) | (h[16] << 16) | (h[17] << 24);
		return dib == 12 || dib == 40 || dib == 56 || dib == 108 || dib == 124;
	}
	static bool MagicTGA(HeaderPtr h, std::streamsize n) noexcept
	{
		if (n < 18) return false;
		const int color_type = h[1];
		if (color_type > 1) return false;

		const int image_type = h[2];
		if (color_type == 1) // colormapped
		{
			if (image_type != 1 && image_type != 9) return false;
			const int cmap_bits = h[7];
			if (cmap_bits != 8 && cmap_bits != 15 && cmap_bits != 16 && cmap_bits != 24 && cmap_bits != 32) return false;
		}
		else
		{
			if (image_type != 2 && image_type != 3 && image_type != 10 && image_type != 11) return false;
		}

		const int width = h[12] | (h[13] << 8);
		const int height = h[14] | (h[15] << 8);
		if (width < 1 || height < 1) return false;

		const int bpp = h[16];
		if (color_type == 1 && bpp != 8 && bpp != 16) return false;
		if (bpp != 8 && bpp != 15 && bpp != 16 && bpp != 24 && bpp != 32) return false;
		return true;
	}
	static bool MagicHDR(HeaderPtr h, std::streamsize n) noexcept {
	}

	// Extension container
	struct FormatInfo
	{
		const char* extension;
		FORMAT_SUPPORT support;
		bool (*magic)(HeaderPtr, std::streamsize);
	};
	static constexpr std::array<FormatInfo, FORMAT::AMOUNT> ms_Formats =
	{
		FormatInfo{ "jpg",  RW, MagicJPG },
		FormatInfo{ "png",  RW, MagicPNG },
		FormatInfo{ "tga",  RW, MagicTGA },
		FormatInfo{ "bmp",  RW, MagicBMP },
		FormatInfo{ "psd",  R,  MagicPSD },
		FormatInfo{ "gif",  R,  MagicGIF },
		FormatInfo{ "pic",  R,  MagicPIC },
		FormatInfo{ "hdr",  None,  nullptr },
		FormatInfo{ "pnm",  R,  MagicPNM },
		FormatInfo{ "webp", R,  MagicWEBP },
	};

	// Validates extension via magic tests (only supported). Returns extension id or -1 as error.
	static int GetFormatByMagic(std::string_view filepath) noexcept
	{
		std::ifstream f(filepath.data(), std::ios::binary);
		if (!f) return -1;

		unsigned char h[96]{}; // PIC test reaches offset 92
		f.read(reinterpret_cast<char*>(h), static_cast<std::streamsize>(sizeof(h)));
		const std::streamsize n = f.gcount();

		static constexpr std::array<int, FORMAT::AMOUNT> order = { JPG, PNG, BMP, GIF, PSD, PIC, PNM, WEBP, HDR, TGA }; // Custom order, TGA always last.
		for (const int id : order)
			if (ms_Formats[id].magic && ms_Formats[id].magic(h, n)) return id;

		return -1;
	}

	// Returns extension id (only supported) or -1 as error.
	static int GetFormatByExtension(std::string_view extension) noexcept
	{
		for (int id = 0; id < FORMAT::AMOUNT; ++id)
			if (extension == ms_Formats[id].extension) return id;

		return -1;
	}

	std::pair<std::string, std::string> ImageConverter::PrepareExtensions(std::string_view in_filepath, std::string_view out_filepath) noexcept
	{
		std::string in_extension{ in_filepath.substr(in_filepath.find_last_of('.') + 1) };
		std::string out_extension{ out_filepath.substr(out_filepath.find_last_of('.') + 1) };

		// Make lower-case
		std::transform(in_extension.begin(), in_extension.end(), in_extension.begin(), [](unsigned char c) {return std::tolower(c);});
		std::transform(out_extension.begin(), out_extension.end(), out_extension.begin(), [](unsigned char c) {return std::tolower(c);});

		// JPEG -> JPG
		if (in_extension == "jpeg") in_extension = "jpg";
		if (out_extension == "jpeg") out_extension = "jpg";

		return std::make_pair(in_extension, out_extension);
	}

	// 0 - ok
	// 3 - invalid file format
	// 4 - invalid in extension
	// 5 - invalid out extension
	std::tuple<int, int, int> ImageConverter::CheckValidness(std::string_view in_filepath, std::string_view out_filepath)
	{
		auto extensions{ PrepareExtensions(in_filepath, out_filepath) };

		FORMAT in_id{ GetFormatByExtension(extensions.first) };
		if (in_id < 0 || !(ms_Formats[in_id].support & R)) return std::make_tuple(4, 0, 0);

		const FORMAT out_id{ GetFormatByExtension(extensions.second) };
		if (out_id < 0 || !(ms_Formats[out_id].support & W)) return std::make_tuple(5, 0, 0);

		const FORMAT magic{ GetFormatByMagic(in_filepath) };
		if (magic < 0 || !(ms_Formats[magic].support & R)) return std::make_tuple(3, 0, 0);
		if (magic != in_id) in_id = magic;

		return std::make_tuple(0, in_id, out_id);
	}

	// 0 - ok
	// 1 - err
	int ImageConverter::LoadImage(std::string_view filepath, const int formatID, unsigned char*& image_data, int* width, int* height, int* channels) noexcept
	{
		if (formatID != WEBP)
		{
			image_data = stbi_load(filepath.data(), width, height, channels, 0);
		}
		else
		{
			/*jebp_image_t image{};
			if (jebp_read(&image, filepath.data()) != JEBP_OK) return 1;

			image_data = reinterpret_cast<unsigned char*>(image.pixels);
			*width = static_cast<int>(image.width);
			*height = static_cast<int>(image.height);
			*channels = 4;*/

			std::ifstream file(filepath.data(), std::ios::binary | std::ios::ate);
			if (!file) return 1;

			const std::streamsize size = file.tellg();
			if (size <= 0) return 1;

			file.seekg(0, std::ios::beg);
			std::vector<uint8_t> buffer(static_cast<size_t>(size));
			if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) return 1;

			image_data = WebPDecodeRGBA(buffer.data(), buffer.size(), width, height);

			*channels = 4;
		}

		return image_data == nullptr;
	}

	// 0 - ok
	// 1 - er
	int ImageConverter::CreateImage(std::string_view filepath, const int extensionID, const unsigned char* image_data, int width, int height, int channels) noexcept
	{
		int status{ -1 };
		switch (extensionID)
		{
		case JPG:
			// int stbi_write_jpg(char const *filename, int w, int h, int comp, const void *data, int quality);
			status = stbi_write_jpg(filepath.data(), width, height, channels, image_data, 100);
			break;
		case PNG:
			// int stbi_write_png(char const *filename, int w, int h, int comp, const void *data, int stride_in_bytes);
			status = stbi_write_png(filepath.data(), width, height, channels, image_data, width * channels);
			break;
		case TGA:
			// int stbi_write_tga(char const *filename, int w, int h, int comp, const void *data);
			status = stbi_write_tga(filepath.data(), width, height, channels, image_data);
			break;
		case BMP:
			// int stbi_write_bmp(char const *filename, int w, int h, int comp, const void *data);
			status = stbi_write_bmp(filepath.data(), width, height, channels, image_data);
			break;
		case PSD:
			break;
		case GIF:
			break;
		case PIC:
			break;
		case HDR:
			// int stbi_write_hdr(char const *filename, int w, int h, int comp, const float *data);
			//status = stbi_write_hdr(filepath.data(), width, height, channels, hdr_data);
			break;
		case PNM:
			break;
		case WEBP:
			break;
		default:
			break;
		}

		if (status) return 0;
		else return 1;
	}

	// status code:
	// 0 - ok
	// 1 - unknown err
	// 2 - invalid in_file path
	// 3 - invalid out_file path
	// 4 - invalid in_file's extension
	// 5 - invalid out_file's extension
	// 6 - file loading failure
	// 7 - file creation failure
	int ImageConverter::Convert(std::string_view in_filepath, std::string_view out_filepath) noexcept
	{
		// Check filepath
		if (!in_filepath.size()) return 2; // invalid in_file
		if (!out_filepath.size()) return 3; // invalid out_file

		// Check
		auto tuple{ CheckValidness(in_filepath, out_filepath) };
		if (std::get<0>(tuple) < 0) return std::get<0>(tuple);
		//

		// Image data
		unsigned char* img_data{ nullptr };
		int width{ 0 };
		int height{ 0 };
		int channels{ 0 };

		// Loading image
		auto load_status{ LoadImage(in_filepath, std::get<1>(tuple), img_data, &width, &height, &channels) };
		if (load_status) return load_status;

		// Creating image
		auto create_status{ CreateImage(out_filepath, std::get<2>(tuple), img_data, width, height, channels) };
		if (create_status) return create_status;

		// Free image data
		if (std::get<1>(tuple) != WEBP) {
			stbi_image_free(img_data);
		}
		else {
			WebPFree(img_data);
		}

		return 0;
	}
}