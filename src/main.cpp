#include <iostream>

#include <image-extension-changer/command-arg-parser.hpp>

int main(int argc, char** argv)
{
	imgexc::CommandArgParser a;

	a.BeginArg()
		.Label("input")
		.Keys({"i", "I", "input"})
		.RequiredArg(false)
		.RequiedParam(true)
		.Help("Input file");
	

	std::cout << "Hello CMake." << std::endl;
	system("pause");
	return 0;
}