//#pragma once
//#ifndef H_IMAGECONVERTER
//
//#include <string>
//#include <unordered_map>
//
//namespace imgexc
//{
//	class ImageConverter
//	{
//		ImageConverter() = delete;
//
//		static std::unordered_map<std::string, std::pair<int, std::string>> m_SupportedExtensions;
//
//		static std::pair<std::string, std::string> PrepareExtension(std::string_view in_filepath, std::string_view out_filepath) noexcept;
//		static int CheckExtensions(const std::string& in_extension, const std::string& out_extension) noexcept;
//		static int LoadImage(std::string_view filepath, const std::string& extension, unsigned char* &image_data, int* width, int* height, int* channels) noexcept;
//		static int FreeImage(unsigned char* image_data) noexcept;
//		static int CreateImage(std::string_view filepath, const std::string& extension, const unsigned char* image_data, int width, int height, int channels) noexcept;
//	public:
//		static int Convert(std::string_view in_filepath, std::string_view out_filepath) noexcept;
//	};
//}
//
//#endif

#pragma once
#ifndef H_IMAGECONVERTER

#include <string>
#include <unordered_map>

namespace imgexc {

    /// <summary>
    /// Static utility class for converting images between various formats.
    /// Utilizes the stb_image and stb_image_write libraries.
    /// </summary>
    class ImageConverter {
        ImageConverter() = delete;

        /// <summary>
        /// Map of supported extensions, their internal IDs, and access permissions ("R" for Read, "W" for Write).
        /// </summary>
        static std::unordered_map<std::string, std::pair<int, std::string>> m_SupportedExtensions;

        /// <summary>
        /// Extracts file extensions from file paths, converts them to lowercase, and normalizes "jpeg" to "jpg".
        /// </summary>
        /// <param name="in_filepath">Path to the source input file.</param>
        /// <param name="out_filepath">Path to the target output file.</param>
        /// <returns>A pair of strings: (input_extension, output_extension).</returns>
        static std::pair<std::string, std::string> PrepareExtension(std::string_view in_filepath, std::string_view out_filepath) noexcept;

        /// <summary>
        /// Validates whether the input and output extensions are supported for reading and writing respectively.
        /// </summary>
        /// <param name="in_extension">The input file extension (must be lowercase).</param>
        /// <param name="out_extension">The output file extension (must be lowercase).</param>
        /// <returns>
        /// <para>0 — Extensions are valid or identical; </para>
        /// <para>4 — Invalid or unsupported input extension; </para>
        /// <para>5 — Invalid or unsupported output extension;</para>
        /// </returns>
        static int CheckExtensions(const std::string& in_extension, const std::string& out_extension) noexcept;

        /// <summary>
        /// Loads image data from a file into memory.
        /// </summary>
        /// <param name="filepath">Path to the image file.</param>
        /// <param name="extension">The image file extension.</param>
        /// <param name="image_data">Reference to a pointer where the pixel data array will be allocated.</param>
        /// <param name="width">Pointer to store the image width.</param>
        /// <param name="height">Pointer to store the image height.</param>
        /// <param name="channels">Pointer to store the number of color channels (e.g., RGB, RGBA).</param>
        /// <returns>
        /// <para>0 — success;</para>
        /// <para>1 — failed to load the file;</para>
        /// </returns>
        static int LoadImage(std::string_view filepath, const std::string& extension, unsigned char*& image_data, int* width, int* height, int* channels) noexcept;

        /// <summary>
        /// Frees the allocated memory used by the image data.
        /// </summary>
        /// <param name="image_data">Pointer to the pixel data to be freed.</param>
        /// <returns>always returns 0.</returns>
        static int FreeImage(unsigned char* image_data) noexcept;

        /// <summary>
        /// Creates and saves an image file to disk.
        /// </summary>
        /// <param name="filepath">Destination path for the new image file.</param>
        /// <param name="extension">The target file extension.</param>
        /// <param name="image_data">Pointer to the raw pixel buffer.</param>
        /// <param name="width">Width of the image.</param>
        /// <param name="height">Height of the image.</param>
        /// <param name="channels">Number of image channels.</param>
        /// <returns>
        /// <para>0 — success;</para>
        /// <para>1 — failed to create the file;</para>
        /// </returns>
        static int CreateImage(std::string_view filepath, const std::string& extension, const unsigned char* image_data, int width, int height, int channels) noexcept;

    public:
        /// <summary>
        /// Converts an image file from one format to another.
        /// </summary>
        /// <param name="in_filepath">Path to the source image file.</param>
        /// <param name="out_filepath">Path to ouput image file.</param>
        /// <returns>
        /// Execution status code:
        /// <para>0 — success</para>
        /// <para>1 — unknown / general error</para>
        /// <para>2 — invalid input file path</para>
        /// <para>3 — invalid output file path</para>
        /// <para>4 — invalid/unsupported input file extension</para>
        /// <para>5 — invalid/unsupported output file extension</para>
        /// <para>6 — image loading failure</para>
        /// <para>7 — image creation failure</para>
        /// </returns>
        static int Convert(std::string_view in_filepath, std::string_view out_filepath) noexcept;
    };
}
#endif
