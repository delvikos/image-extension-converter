#include "Application.hpp"

#include <core/FileSearcher.hpp>
#include <core/ImageConverter.hpp>

#include <indicators/progress_bar.hpp>

#include <iostream>
#include <format>

namespace fs = std::filesystem;

namespace imgexc
{
	
	bool Application::Init() &
	{
		// Options
		sm_Parser

			.BeginArg()
			.Label("help")
			.Keys({ "h", "help" })
			.ParamNotExist()
			.Description("Print help info.")
			.EndArg()

			.BeginArg()
			.Label("version")
			.Keys({ "v", "version" })
			.ParamNotExist()
			.Description("Print version.")
			.EndArg()

			.BeginArg()
			.Label("in")
			.Keys({ "i", "in" })
			.ParamAmount(-1)
			.ParamRequired()
			.Description("Select images to convert.")
			.EndArg()

			.BeginArg()
			.Label("out")
			.Keys({ "o", "out" })
			.ParamAmount(1)
			.ParamRequired()
			.Description("Folder to store converted images.")
			.EndArg()

			.BeginArg()
			.Label("extension")
			.Keys({ "e", "extension" })
			.ParamAmount(1)
			.ParamRequired()
			.Description("New extension for files (e.g., `png`, `jpg`).")
			.EndArg()

			.BeginArg()
			.Label("remove")
			.Keys({ "r"})
			.ParamNotExist()
			.Description("Remove source files.")
			.EndArg()

			.BeginArg()
			.Label("remove-yes")
			.Keys({ "remove-yes" })
			.ParamNotExist()
			.Description("Always agree with file removing.")
			.EndArg()

			.BeginArg()
			.Label("replace-yes")
			.Keys({ "replace-yes" })
			.ParamNotExist()
			.Description("Always replace the same filepath.")
			.EndArg()

			.BeginArg()
			.Label("replace-no")
			.Keys({ "replace-no" })
			.ParamNotExist()
			.Description("Never replace the same filepath.")
			.EndArg();
		//

		return true;
	}

	bool imgexc::Application::Process(int argc, char** argv) &
	{
		auto args{ sm_Parser.Parse(argc, argv) };

		// Check input args
		if (!args.IsCorrect())
		{
			std::string error_message;
			switch (args.StatusCode())
			{
			case 1:
				error_message = std::format("Missing space after a closing quote: \"{}\"", args.StatusMessage());
				break;
			case 2:
				error_message = std::format("Expected a closing quote: \"{}\"", args.StatusMessage());
				break;
			case 3:
				error_message = std::format("Unknown key/flag encountered: \"{}\"", args.StatusMessage());
				break;
			case 4:
				error_message = std::format("Insufficient parameters provided for the key: \"{}\"", args.StatusMessage());
				break;
			case 5:
				error_message = std::format("Key is configured to accept no parameters: \"{}\"", args.StatusMessage());
				break;
			case 6:
				error_message = std::format("Unexpected parameter encountered: \"{}\"", args.StatusMessage());
				break;
			case 7:
				error_message = std::format("Parameter ambiguity (multiple matching target keys): \"{}\"", args.StatusMessage());
				break;
			case 8:
				error_message = std::format("Key duplication found: \"{}\"", args.StatusMessage());
				break;
			default:
				error_message = "Unknown arg parsing failure!";
				break;
			}
			PrintErrorString(error_message);
			return false;
		}
		//
#pragma region Logic
		// No args -> help info
		if (args.GetArgs().size() == 0)
		{
			PrintHelpMessage();
		}
		//

		// Help
		if (args.HasArg("help"))
		{
			PrintHelpMessage();
		}
		//

		// Version
		if (args.HasArg("version"))
		{
			std::cout << sm_Version << "\n";
		}
		//

		// Convert
		auto in = args.Arg("in");
		auto out = args.Arg("out");
		auto ex = args.Arg("extension");
		if (in.has_value() || out.has_value() || ex.has_value())
		{
			if (!in.has_value())
			{
				PrintErrorString("required \"-i <files>\"");
				return false;
			}

			if (!out.has_value())
			{
				PrintErrorString("required \"-o <folder>\"");
				return false;
			}

			if (!ex.has_value())
			{
				PrintErrorString("required \"-e <extension>\"");
				return false;
			}

			// Search source files
			auto files{ FileSearcher::Find(in->begin(), in->end()) };
			if (!files.has_value())
			{
				auto err{ files.error() };
				std::string error_message;
				switch (err.first)
				{
				case 1:
					error_message = std::format("File does not exist or it is not a regular file!\nPath: \"{}\"\n", err.second);
					break;
				case 2:
					error_message = std::format("Duplicated paths!\nPath: \"{}\"\n", err.second);
					break;
				default:
					error_message = "Unknown error!";
					break;
				}

				PrintErrorString(error_message);
				return false;
			}
			//

			// Converting
			// Remove flag
			bool remove_source_file{ false };
			if (args.HasArg("remove"))
			{
				if (args.HasArg("remove-yes")) remove_source_file = true;
				else remove_source_file = AwaitConfirm("Confirm source file removing, [y/n]? ", "y", "n");
			}

			std::string extension(ex.value().front());

			fs::path target_directory (out.value().front());
			if (!fs::exists(target_directory)) fs::create_directories(target_directory);

			// Progress bar init
			indicators::ProgressBar bar{
			  indicators::option::BarWidth{50},
			  indicators::option::Start{"["},
			  indicators::option::Fill{"="},
			  indicators::option::Lead{">"},
			  indicators::option::Remainder{" "},
			  indicators::option::End{"]"},
			  indicators::option::ShowPercentage{true},
			  indicators::option::FontStyles{std::vector<indicators::FontStyle>{indicators::FontStyle::bold}}
			};
			float progress_current = 0;
			float progress_step = 100.0f / files->size();
			//

			int convert_success = 0;
			int convert_failure = 0;
			std::string error_message;
			int replace_flag{ 0 }; // 0 - not answered, 1 - replace; 2 - no replace
			for (auto& in_filepath : files.value())
			{
				// Make output filepath
				std::string name (in_filepath.stem().string());
				fs::path out_filepath = target_directory;
				out_filepath /= std::format("{}.{}", name, extension);

				// Replacement check
				if (fs::exists(out_filepath))
				{
					if (replace_flag == 0)
					{
						if (args.HasArg("replace-yes")) replace_flag = 1;
						else if (args.HasArg("replace-no")) replace_flag = 2;
						else replace_flag = AwaitConfirm("File with the same name was found in target folder. Replace, [y/n]? ", "y", "n")? 1 : 2;
					}
					
					if (replace_flag == 2)
					{
						int number_current{ 1 };
						while (fs::exists(out_filepath))
						{
							out_filepath = target_directory;

							std::regex reg(".* \\(\\d+\\)");
							if (std::regex_match(name, reg))
							{
								auto last_open_bracket{ name.find_last_of('(') + 1 };
								auto last_close_bracket{ name.find_last_of(')') };

								number_current = 1 + std::stoi(name.substr(last_open_bracket, last_close_bracket - last_open_bracket));
								out_filepath /= std::format("{} ({}).{}", name.substr(0, last_open_bracket - 2), number_current, extension);
							}
							else
							{
								out_filepath /= std::format("{} ({}).{}", name, number_current, extension);
							}

							name = out_filepath.stem().string();
						}
					}
				}
				//

				int convert_status{ ImageConverter::Convert(in_filepath.string(), out_filepath.string()) };
				// Check convert status
				if (convert_status != 0)
				{
					switch (convert_status)
					{
					case 2:
						error_message += std::format("Invalid input filepath!\nFile: \"{}\"\n\n", in_filepath.string());
						break;
					case 3:
						error_message += std::format("Invalid output filepath!\nFile: \"{}\"\n\n", out_filepath.string());
						break;
					case 4:
						error_message += std::format("Invalid or unsupported input file extension!\nExtension: \"{}\"\nFile: \"{}\"\n\n", in_filepath.extension().string(), in_filepath.string());
						break;
					case 5:
						error_message += std::format("Invalid or unsupported output file extension!\nExtension: \"{}\"\nFile: \"{}\"\n\n", out_filepath.extension().string(), out_filepath.string());
						break;
					case 6:
						error_message += std::format("Image loading failure!\nPath: \"{}\"\n\n", in_filepath.string());
						break;
					case 7:
						error_message += std::format("Image creation failure!\nPath: \"{}\"\n\n", out_filepath.string());
						break;
					case 1:
					default:
						error_message += std::format("Unknown image converting failure!\nFile: \"{}\"\nTo Extension: \"{}\"\n\n", in_filepath.string(), out_filepath.extension().string());
						break;
					}

					++convert_failure;
					continue;
				}

				// Remove source file if required
				if (remove_source_file) fs::remove(in_filepath);
				++convert_success;

				// Update progress bar
				progress_current += progress_step;
				bar.set_progress(std::round(progress_current));
			}

			if (!error_message.empty()) std::cout << error_message << "\n";
			//
			std::cout << std::format("\nsuccess: {}\tfailure: {}\n", convert_success, convert_failure);
		}
		//
#pragma endregion
		return true;
	}

	/*
		error: {info}
		For more information, try "imgexc --help".
	*/
	inline void Application::PrintErrorString(std::string_view info)
	{
		std::cout << std::format("error: {}\nFor more information, try \"imgexc --help\".\n", info);
	}

	inline void Application::PrintHelpMessage()
	{
		std::cout << std::format("Console utility for converting image files' format.\n\n[Options]\n\n{}\n", sm_Parser.GetArgsDescription());
	}

	bool Application::AwaitConfirm(std::string_view message, std::string_view agree, std::string_view decline)
	{
		while (true)
		{
			std::cout << message;
			std::string response;
			std::cin >> response;

			if (response == agree) return true;
			else if (response == decline) return false;
		}
	}
}