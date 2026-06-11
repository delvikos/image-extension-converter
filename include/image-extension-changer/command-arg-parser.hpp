#include <string>
#include <list>
#include <unordered_map>
#include <initializer_list>
#include <memory>
#include <cassert>
#include <optional>
#include <functional>
#include <format>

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
			ArgWrapper& Label(std::string label);
			ArgWrapper& Keys(std::initializer_list<std::string> key_list);
			ArgWrapper& RequiredArg(bool required);
			ArgWrapper& RequiedParam(bool required);
			ArgWrapper& Description(std::string description);
			CommandArgParser& EndArg();
		private:
			ArgTemplate template_;
			CommandArgParser& parent_parser_;

			ArgWrapper(CommandArgParser& parser);
			friend class CommandArgParser;
		};
		using ArgContainer = std::list<std::string>;
	private:
		bool ProcessArgs_impl(std::list<std::string>&& lexems);

		bool Tokenize(std::string_view raw_string, std::list<std::string>& tokens)&;
	private:
		std::list<ArgTemplate> arg_signatures_;
	public:
		/*
		*	Begins arg settings;
		*/
		ArgWrapper BeginArg() &;
		/*
		*	Processes string. Returns 0 if input is correct.
		*/
		bool ProcessArgs(std::string input) &;
		/*
		*	Processes char* array. Returns 0 if input is correct.
		*/
		bool ProcessArgs(int argc, char** argv) &;

		std::string GetDescription() &;

		std::string GetError();

		std::optional<std::reference_wrapper<const CommandArgParser::ArgContainer>> GetParams(std::string arg_label)&;

		//mutex ArgWrapper::EndArg()

#ifdef IMGEXC_TEST
		friend class test_CommandArgParser;
#endif // IMGEXC_TEST
	};
}