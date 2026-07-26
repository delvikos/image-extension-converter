#pragma once
#ifndef H_FILESEARCHER
#define H_FILESEARCHER

#include <filesystem>
#include <regex>
#include <vector>
#include <expected>

namespace imgexc
{
	/// <summary>
	/// Static class for searching files supporting masks ('*' and '?').
	/// </summary>
	class FileSearcher
	{
		FileSearcher() = delete;

		/// <summary>
		/// Recursively processes a path mask starting from the given iterator position.
		/// </summary>
		/// <param name="parent_folder_path">Current parent directory for searching.</param>
		/// <param name="path">The original path with mask (absolute path).</param>
		/// <param name="path_start_point">Iterator pointing to the current path component to process.</param>
		/// <param name="paths">Output vector for collecting found file paths.</param>
		static void ProcessMask(std::filesystem::path parent_folder_path, const std::filesystem::path& path, const std::filesystem::path::iterator& path_start_point, std::vector<std::filesystem::path>& paths) noexcept;

		/// <summary>
		/// Converts a token containing wildcards into a regular expression.
		/// </summary>
		/// <param name="token">String token that include '*' and '?' characters.</param>
		/// <returns>std::regex object matching the wildcard pattern.</returns>
		static std::regex PrepareRegex(std::string token) noexcept;

	public:
		/// <summary>
		/// Finds all files matching the provided paths or masks.
		/// </summary>
		/// <param name="begin">Start iterator of the range of path strings (or masks).</param>
		/// <param name="end">End iterator of the range.</param>
		/// <returns>
		/// On success, a std::expected containing a vector of unique absolute paths to the found files.
		/// On failure, a std::unexpected with an error code:
		/// <list type="bullet">
		///   <item><description>1 – if a file does not exist or is not a regular file.</description></item>
		///   <item><description>2 – if a duplicate path is encountered among the input entries.</description></item>
		/// </list>
		/// </returns>
		template<class Iterator>
			requires requires (Iterator it) { ++it; it++; *it; }
		static std::expected<std::vector<std::filesystem::path>, std::pair<int, std::string>> Find(Iterator begin, Iterator end) noexcept
		{
			std::vector<std::filesystem::path> paths;

			// Non-mask and mask paths separeted to prevent a duplicating error when adding non-mask path after mask path.

			// Process all non-mask paths
			for (auto it{ begin }; it != end; ++it)
			{
				std::string_view token(*it);
				if (!(token.contains('*') || token.contains('?')))
				{
					auto path{ std::filesystem::absolute(token) };
					if (std::filesystem::exists(path) && std::filesystem::is_regular_file(path))
					{
						if (std::find(paths.begin(), paths.end(), path) == paths.end())
							paths.push_back(path);
						else
							return std::unexpected(std::make_pair(2, path.string()));
					}
					else
					{
						return std::unexpected(std::make_pair(1, path.string()));
					}
					
				}
			}

			// Process all mask paths
			for (auto it{ begin }; it != end; ++it)
			{
				std::string_view token(*it);
				if (token.contains('*') || token.contains('?'))
				{
					auto path{ std::filesystem::absolute(token) };
					ProcessMask(path.root_path(), path, (++(++path.begin())), paths);
				}
			}

			paths.shrink_to_fit();
			return paths;
		}
	};
}
#endif