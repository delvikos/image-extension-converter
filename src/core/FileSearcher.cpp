#include "FileSearcher.hpp"

namespace imgexc
{
	std::regex FileSearcher::PrepareRegex(std::string token) noexcept
	{
		for (size_t i = token.find('.'); i != std::string_view::npos;)
		{
			token.insert(i, "\\");

			i = token.find('.', i + 2);
		}
		for (size_t i = token.find('?'); i != std::string_view::npos;)
		{
			token.erase(i, 1);
			token.insert(i, ".{1}");

			i = token.find('?', i);
		}
		for (size_t i = token.find('*'); i != std::string_view::npos;)
		{
			token.insert(i, ".");

			i = token.find('*', i + 2);
		}
		return std::regex(token);
	}

	void FileSearcher::ProcessMask(std::filesystem::path parent_folder_path, const std::filesystem::path& path, const std::filesystem::path::iterator& path_start_point, std::vector<std::filesystem::path>& paths) noexcept
	{
		for (auto it{ path_start_point }, it_end{ path.end() }; it != it_end; ++it)
		{
			auto token{ it->string() };
			if (token.contains('*') || token.contains('?'))
			{
				auto reg{ PrepareRegex(token) };

				for (auto const& dir_entry : std::filesystem::directory_iterator{ parent_folder_path })
				{
					if (std::regex_match(dir_entry.path().filename().string(), reg))
					{
						auto current{ std::filesystem::absolute(dir_entry.path()) };

						if (std::filesystem::is_directory(current))
						{
							auto new_parent {current};
							auto new_it { it };
							ProcessMask(new_parent, path, ++new_it, paths);
						}
						else if (std::filesystem::is_regular_file(current))
						{
							if (std::find(paths.begin(), paths.end(), current) == paths.end())
								paths.push_back(current);
						}
					}
				}

				break;
			}
			else
			{
				parent_folder_path /= *it;
			}

			if (!std::filesystem::exists(parent_folder_path)) break;
		}
	}
}