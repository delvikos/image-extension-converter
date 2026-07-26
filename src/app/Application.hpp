#pragma once
#ifndef H_APPLICATION

#include <core/command-arg-parser.hpp>

namespace imgexc
{
	class Application
	{
		inline static const std::string sm_Version = "1.0.0" ;
		inline static CommandArgParser sm_Parser;

		inline void PrintHelpMessage();
		inline void PrintErrorString(std::string_view info);
		static bool AwaitConfirm(std::string_view message, std::string_view agree, std::string_view decline);
	public:
		bool Init() &;
		bool Process(int argc, char** argv) &;
	};
}

#endif