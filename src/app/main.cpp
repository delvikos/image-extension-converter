#include <app/Application.hpp>

int main(int argc, char** argv)
{
	imgexc::Application app;

	app.Init();
	app.Process(argc, argv);

	return 0;
}