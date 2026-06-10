#include <string>
#include <list>
#include <array>
#include <initializer_list>
#include <memory>
#include <cassert>

namespace imgexc
{
	/*
	*	Class parses args input from console.
	*/
	class CommandArgParser final
	{
	private:
		struct ArgTemplate final
		{
			std::string label_;
			std::list<std::string> keys_;
			bool has_short_key = false;
			bool is_arg_required_ = false;
			bool is_param_required_ = false;
			std::string description_;
		};
		class ArgWrapper final
		{
		public:
			ArgWrapper& Label(std::string label)&;
			ArgWrapper& Keys(std::initializer_list<std::string> key_list)&;
			ArgWrapper& RequiredArg(bool required)&;
			ArgWrapper& RequiedParam(bool required)&;
			ArgWrapper& Description(std::string description)&;
			void EndArg()&;
		private:
			ArgTemplate template_;
			CommandArgParser& parent_parser_;

			ArgWrapper(CommandArgParser& parser);
			friend class CommandArgParser;
		};
	private:
		int ProcessArgs_impl(std::list<std::string>&& lexems);
	
	private:
		int error_ = 0;
		static const std::array<std::string, 3> error_messages_;

		std::unique_ptr<ArgWrapper> arg_template_;

		std::list<ArgTemplate> args_;
	public:
		/*
		*	Begins arg settings;
		*/
		ArgWrapper& BeginArg() &;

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

#ifdef IMGEXC_TEST
		friend class test_CommandArgParser;
#endif // IMGEXC_TEST

	};
#ifdef IMGEXC_TEST
	class test_CommandArgParser;
#endif // IMGEXC_TEST
}