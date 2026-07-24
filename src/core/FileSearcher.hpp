#include <filesystem>
#include <regex>
#include <vector>
#include <expected>

namespace imgexc
{
	class FileSearcher
	{
		FileSearcher() = delete;

		static void ProcessMask(std::filesystem::path parent_folder_path, const std::filesystem::path& path, const std::filesystem::path::iterator& path_start_point, std::vector<std::filesystem::path>& paths) noexcept;
		static std::regex PrepareRegex(std::string token) noexcept;
	public:
		// 1 - file invalid or not exists
		// 2 - duplicate input
		static std::expected<std::vector<std::filesystem::path>, int> Find(std::initializer_list<std::string_view> args) noexcept;
	};
}