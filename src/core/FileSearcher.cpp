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
							if (std::find(paths.begin(), paths.end(), path) == paths.end())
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

	std::expected<std::vector<std::filesystem::path>, int> FileSearcher::Find(std::initializer_list<std::string_view> args) noexcept
	{
		std::vector<std::filesystem::path> paths;

		for (auto it : args)
		{
			auto path{ std::filesystem::absolute(it) };
			if (it.contains('*') || it.contains('?'))
			{
				ProcessMask(path.root_path(), path, (++(++path.begin())), paths);
			}
			else if (std::filesystem::exists(path) && std::filesystem::is_regular_file(path))
			{
				if(std::find(paths.begin(), paths.end(), path) == paths.end())
					paths.push_back(path);
				else
					return std::unexpected(2);
			}
			else
			{
				return std::unexpected(1);
			}
		}

		paths.shrink_to_fit();
		return paths;
	}
}