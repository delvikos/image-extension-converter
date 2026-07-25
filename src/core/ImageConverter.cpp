#include "ImageConverter.hpp"

#include <algorithm>
#include <cctype>

#define STB_IMAGE_IMPLEMENTATION
#include <core/vendor/stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <core/vendor/stb_image_write.h>

namespace imgexc
{
	enum EXTENSION
	{
		JPG = 0,
		PNG,
		TGA,
		BMP,
		PSD,
		GIF,
		PIC,
		HDR,
		PNM
	};

	std::unordered_map<std::string, std::pair<int, std::string>> ImageConverter::m_SupportedExtensions =
	{
		{ "jpg", { JPG, "RW" } },
		{ "png", { PNG, "RW" } },
		{ "tga", { TGA, "RW" } },
		{ "bmp", { BMP, "RW" } },
		{ "psd", { PSD, "R"  } },
		{ "gif", { GIF, "R"  } },
		{ "pic", { PIC, "R"  } },
		//{ "hdr", { HDR, "RW" } },
		{ "pnm", { PNM, "R"  } }
	};


	std::pair<std::string, std::string> ImageConverter::PrepareExtension(std::string_view in_filepath, std::string_view out_filepath) noexcept
	{
		std::string_view in_extension{ in_filepath.substr(in_filepath.find_last_of('.') + 1) };
		std::string_view out_extension{ out_filepath.substr(out_filepath.find_last_of('.') + 1) };

		std::string in;
		if (in_extension == "jpeg") in = "jpg";
		else in = in_extension;

		std::string out;
		if (out_extension == "jpeg") out = "jpg";
		else out = out_extension;

		// Make lower-case
		std::transform(in.begin(), in.end(), in.begin(), [](unsigned char c) {return std::tolower(c);});
		std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {return std::tolower(c);});

		return std::make_pair(in, out);
	}

	// 0 - ok
	// 4 - invalid in extension
	// 5 - invalid out extension
	int ImageConverter::CheckExtensions(const std::string& in_extension, const std::string& out_extension) noexcept
	{
		if (in_extension == out_extension) return 0;

		auto in_it{ m_SupportedExtensions.find(in_extension) };
		auto out_it{ m_SupportedExtensions.find(out_extension) };
		if (in_it == m_SupportedExtensions.end() || in_it->second.second.find("R") == in_it->second.second.npos) return 4;
		if (out_it == m_SupportedExtensions.end() || out_it->second.second.find("W") == out_it->second.second.npos) return 5;

		return 0;
	}

	// 0 - ok
	// 1 - err
	int ImageConverter::LoadImage(std::string_view filepath, const std::string& extension, unsigned char* &image_data, int* width, int* height, int* channels) noexcept
	{
		image_data = stbi_load(filepath.data(), width, height, channels, 0);

		if (image_data != nullptr) return 0;
		else return 1;
	}

	// Always returns 0 (ok).
	int ImageConverter::FreeImage(unsigned char* image_data) noexcept
	{
		stbi_image_free(image_data);
		return 0;
	}

	// 0 - ok
	// 1 - er
	int ImageConverter::CreateImage(std::string_view filepath, const std::string& extension, const unsigned char* image_data, int width, int height, int channels) noexcept
	{
		auto extension_it{ m_SupportedExtensions.find(extension) };
		if (extension_it == m_SupportedExtensions.end()) return 1;

		int status{ -1 };
		switch (extension_it->second.first)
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
	//
	int ImageConverter::Convert(std::string_view in_filepath, std::string_view out_filepath) noexcept
	{
		// Check in_file
		if (!in_filepath.size())
		{
			return 2; // invalid in_file
		}

		// Check extensions
		auto extensions{ PrepareExtension(in_filepath, out_filepath) };
		auto check_extensions_status{ CheckExtensions(extensions.first, extensions.second) };
		if (check_extensions_status != 0) return check_extensions_status;
		//

		// Image data
		unsigned char* img_data { nullptr };
		int width { 0 };
		int height { 0 };
		int channels { 0 };

		// Loading image
		auto load_status{ LoadImage(in_filepath, extensions.first, img_data, &width, &height, &channels) };
		if (load_status) return load_status;

		// Creating image
		auto create_status{ CreateImage(out_filepath, extensions.second, img_data, width, height, channels) };
		if (create_status) return create_status;

		FreeImage(img_data);
		return 0;
	}
}