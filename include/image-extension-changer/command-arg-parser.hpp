#include <string>
#include <list>
#include <vector>
#include <initializer_list>
#include <memory>
#include <cassert>
#include <optional>
#include <format>

namespace imgexc
{
	/*
	*	Class parses args input from console.
	*/
	class CommandArgParser
	{
	private:
		struct ArgTemplate
		{
			std::string label_;
			std::list<std::string> keys_;
			bool has_short_key_ = false;
			bool is_arg_required_ = false;
			bool has_param_ = false;
			bool is_param_required_ = false;
			std::string description_;
		};
		class ArgWrapper final
		{
		public:
			ArgWrapper& Label(std::string label);
			ArgWrapper& Keys(std::initializer_list<std::string> key_list);
			ArgWrapper& RequiredArg(bool required);
			ArgWrapper& HasParam(bool has_param, bool required = false);
			ArgWrapper& Description(std::string description);
			CommandArgParser& EndArg();
		private:
			ArgTemplate template_;
			CommandArgParser& parent_parser_;

			ArgWrapper(CommandArgParser& parser);
			friend class CommandArgParser;
		};
		class Parsed
		{
		public:
			bool HasArg(const std::string& label) const;
			std::optional<std::list<std::string>> Arg(const std::string& label) const;
			bool IsCorrect() const;
			/*
			*	Status codes:
			*	0 - parse succesfully complete;
			*	1 - err: no space after quote;
			*	2 - err: expected closing quote;
			*	3 - err: unkown key;
			*	4 - err: missing required param;
			*	5 - err: key has not params;
			*	6 - err: unexpected param;
			*	7 - err: some of keys can accept this param;
			*	8 - err: key duplication;
			*	9 - err: missing required key;
			*/
			int StatusCode() const;
			std::string StatusMessage() const;
		protected:
			int status_code_ = 0;
			std::string status_message_;
			std::vector<std::list<std::string>> args_;

			friend CommandArgParser;
		};
	private:
		bool Tokenize(std::string_view raw, std::list<std::string>& tokens_out, Parsed& parsed);
		bool ParseImpl(const std::list<std::string>& tokens_in, Parsed& parsed);

		std::vector<ArgTemplate> arg_signatures_;
	public:
		/*
		*	Begins arg settings;
		*/
		ArgWrapper BeginArg()&;
		/*
		*	Processes string. Returns 0 if input is correct.
		*/
		Parsed Parse(std::string input)&;
		/*
		*	Processes char* array. Returns 0 if input is correct.
		*/
		Parsed Parse(int argc, char** argv)&;

		std::string GetArgsDescription()&;

		//mutex ArgWrapper::EndArg()

#ifdef IMGEXC_TEST
		friend class test_CommandArgParser;
#endif // IMGEXC_TEST
	};
}