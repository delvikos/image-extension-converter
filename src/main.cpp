#include <iostream>
#include <image-extension-changer/command-arg-parser.hpp>

int main(int argc, char** argv)
{
	std::cout << "Hello CMake." << std::endl;

	imgexc::CommandArgParser parser;
	parser.BeginArg()
		.Label("help")
		.Keys({ "h", "help" })
		.EndArg();

	std::vector<std::string> input
	({
		"-h",
		"--help",
		"-h -h",
		"-h a",
		"help",
		"-ha",
		"--helpa"
	});

	for (auto it : input)
	{
		auto parse_res = parser.Parse(it);
		std::cout << std::format("\nparse:\t{}:\nstatus_code:\t{}\nstatus_message:\t{}\n", it, parse_res.StatusCode(), parse_res.StatusMessage());
	}

	return 0;
}