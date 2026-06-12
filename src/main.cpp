#include <iostream>
#include <image-extension-changer/command-arg-parser.hpp>

int main(int argc, char** argv)
{
	std::cout << "Hello CMake.\n" << std::endl;

	imgexc::CommandArgParser parser;
	parser.BeginArg()
		.Label("help")
		.Keys({ "h", "help" })
		.HasParam(true) ///
		.EndArg();

	std::vector<std::string> input
	({
		"-h",
		"--help",
		"-h a",
		"--help a",
		"-h a b c d e",
		"-h -h",
		"help",
		"-ha",
		"--helpa"
	});

	for (auto it : input)
	{
		auto parse_res = parser.Parse(it);
		std::cout << std::format("parse:\t{}:\nstatus_code:\t{}\nstatus_message:\t{}\nparams:\n", it, parse_res.StatusCode(), parse_res.StatusMessage());
		auto param{ parse_res.Arg("help") };
		if (param != std::nullopt)
		{
			for (auto s : *param)
			{
				std::cout << '\t' << s << '\n';
			}
		}
		std::cout << std::endl;
	}

	return 0;
}