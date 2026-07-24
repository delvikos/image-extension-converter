#include <iostream>

#include <core/FileSearcher.hpp>

int main(int argc, char** argv)
{
	auto paths{ imgexc::FileSearcher::Find({
		".",
		"./*",
		"out/*",
		"../out/./*",
		"../cmake*/*",
		"../../../*",
		"D:/other/projects/programming/image-extension-converter/*"
		}) };
	if (!paths.has_value()) return paths.error();
	for (auto it : paths.value())
	{
		std::cout << it << "\n";
	}

	return 0;
}