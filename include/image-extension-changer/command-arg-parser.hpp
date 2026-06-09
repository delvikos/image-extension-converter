#include <string>
#include <list>
#include <array>
#include <initializer_list>

namespace imgexc
{
	/*
	*	Class parses args input from console.
	*/
	class CommandArgParser final
	{
	private:
		class ArgContainer final
		{
		public:
			ArgContainer& Label(std::string label) &;
			ArgContainer& Keys(std::initializer_list<std::string> key_list) &;
			ArgContainer& RequiredArg(bool required) &;
			ArgContainer& RequiedParam(bool required) &;
			ArgContainer& Help(std::string help_message) &;
		private:
			std::string label_;
			std::list<std::string> keys_;
			bool is_arg_required_ = false;
			bool is_param_required_ = false;
			std::string help_message_;

			friend class CommandArgParser;
		};
	private:
		int ProcessArgs_impl(std::list<std::string>&& lexems);
	
	private:
		int error_ = 0;
		static const std::array<std::string, 3> error_messages_;
		std::list<ArgContainer> args_;
	public:
		/*
		*	Begins arg settings;
		*/
		ArgContainer& BeginArg() &;

		/*
		*	Processes string. Returns 0 if input is correct.
		*/
		int ProcessArgs(std::string input) &;
		/*
		*	Processes char* array. Returns 0 if input is correct.
		*/
		int ProcessArgs(int argc, char** argv) &;
		/*
		*	Returns error message or "" if input is correct.
		*/
		std::string GetErrorMessage() &;

		// GET ARG FUNC
	};
}