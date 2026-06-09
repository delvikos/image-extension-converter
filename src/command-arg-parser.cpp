#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	const std::array<std::string, 3> CommandArgParser::error_messages_
	{ {
		"error: \" expected;",
		"error: \' expected;",
		"er2"
	} };

	CommandArgParser::ArgContainer& CommandArgParser::ArgContainer::Label(std::string label) &
	{
		label_ = std::move(label);
		return *this;
	}

	CommandArgParser::ArgContainer& CommandArgParser::ArgContainer::Keys(std::initializer_list<std::string> key_list) &
	{
		for (const auto& it : key_list)
		{
			int key_size(it.size());

			if (!key_size)
				continue;

			if (key_size > 1)
			{
				keys_.push_back(it);
			}
			else
			{
				keys_.push_front(it);
			}
		}
		return *this;
	}

	CommandArgParser::ArgContainer& CommandArgParser::ArgContainer::RequiredArg(bool required) &
	{
		is_arg_required_ = required;
		return *this;
	}

	CommandArgParser::ArgContainer& CommandArgParser::ArgContainer::RequiedParam(bool required) &
	{
		is_param_required_ = required;
		return *this;
	}

	CommandArgParser::ArgContainer& CommandArgParser::ArgContainer::Help(std::string help_message) &
	{
		help_message_ = std::move(help_message);
		return *this;
	}

	CommandArgParser::ArgContainer& CommandArgParser::BeginArg() &
	{
		args_.push_back(ArgContainer());
		return args_.back();
	}

	std::string CommandArgParser::GetErrorMessage()&
	{
		return error_messages_[error_];
	}

	int CommandArgParser::ProcessArgs(std::string input)&
	{
		std::list<std::string> lexems;
		
		for (std::string::size_type first{ input.find_first_not_of(' ')}; first != std::string::npos;)
		{
			std::string::size_type second{};
			
			// Process quotes
			bool quotes{ false };
			if (input[first] == '\"')
			{
				second = input.find_first_of('\"', first + 1);

				if (second == std::string::npos) error_ = 1; return 1;

				quotes = true;
			}
			else if (input[first] == '\'')
			{
				second = input.find_first_of('\'', first + 1);
				if (second == std::string::npos) error_ = 2;  return 2;

				quotes = true;
			}
			//

			if (quotes)
			{
				// Skip quotes, adds zero string no symbols between quotes
				if ( (first + 1) < (second - 1) )
				{
					lexems.push_back(input.substr(first + 1, second - 1));
					
				}
				else
				{
					lexems.push_back(std::string());
				}
			}
			else
			{
				second = input.find_first_of(' ', first + 1);
				if (second == std::string::npos) second = input.size();

				//   -rf asdfdf --esp adf//
				lexems.push_back(input.substr(first, second - 1));
			}

			first = input.find_first_not_of(' ', second + 1);
		}
		
		error_ = CommandArgParser::ProcessArgs_impl(std::move(lexems));
		return error_;
	}

	//////
	int CommandArgParser::ProcessArgs(int argc, char** argv)&
	{
		std::list<std::string> lexems;



		error_ = CommandArgParser::ProcessArgs_impl(std::move(lexems));
		return error_;
	}






	///////
	int CommandArgParser::ProcessArgs_impl(std::list<std::string>&& lexems)
	{
		return error_;
	}

	// get arg func
}