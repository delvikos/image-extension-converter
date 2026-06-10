#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	const std::array<std::string, 3> CommandArgParser::error_messages_
	{ {
		"error: \" expected;",
		"error: \' expected;",
		"er2"
	} };



	CommandArgParser::ArgWrapper& imgexc::CommandArgParser::ArgWrapper::Label(std::string label)& {

		// Check other arg labels
		assert(std::find_if(parent_parser_.args_.begin(), parent_parser_.args_.end(),
			[&](const auto& a) -> bool {
				return a.label_ == label;
			})
			== parent_parser_.args_.end()
			&& "imgexc::CommandArgParser::ArgWrapper::Label(): Arg with this label already exists!");

		template_.label_ = std::move(label);
		return *this;
	}

	CommandArgParser::ArgWrapper& imgexc::CommandArgParser::ArgWrapper::Keys(std::initializer_list<std::string> key_list)&
	{
		// Check if key_list is empty
		assert(static_cast<bool>(key_list.size()) && "imgexc::CommandArgParser::ArgWrapper::Keys() No keys!");

		for (const auto& it : key_list)
		{
			// Check if key is empty
			size_t size{ it.size() };
			assert(static_cast<bool>(size) && "imgexc::CommandArgParser::ArgWrapper::Keys() Empty key!");

			// Process short key
			if (size == 1)
			{
				if (!template_.has_short_key) template_.keys_.push_front("");
				template_.has_short_key = true;

				// Check this arg's short keys
				assert(!template_.keys_.front().contains(it) && "imgexc::CommandArgParser::ArgWrapper::Keys() Arg has equal keys!");

				// Check other args' short keys
				assert(std::find_if(parent_parser_.args_.begin(), parent_parser_.args_.end(),
					[&](const auto& a) -> bool {
						if (!a.has_short_key) return false;
						return a.keys_.front().contains(it);
					})
					== parent_parser_.args_.end()
					&& "imgexc::CommandArgParser::ArgWrapper::Label(): Arg with this key already exists!");

				template_.keys_.front() += it;
			}
			// Process long key
			else
			{
				// Check this arg's long keys
				assert(std::find(template_.keys_.begin(), template_.keys_.end(), it) == template_.keys_.end() && "imgexc::CommandArgParser::ArgWrapper::Keys() Arg has equal keys!");

				// Check other args' long keys
				assert(std::find_if(parent_parser_.args_.begin(), parent_parser_.args_.end(), 
					[&](const auto& a) -> bool
					{
						return (std::find(a.keys_.begin(), a.keys_.end(), it) != a.keys_.end());
					}) 
					== parent_parser_.args_.end() 
					&& "imgexc::CommandArgParser::ArgWrapper::Label(): Arg with this key already exists!");
				
				template_.keys_.push_back(it);
			}
		}

		return *this;
	}

	CommandArgParser::ArgWrapper& imgexc::CommandArgParser::ArgWrapper::RequiredArg(bool required)&
	{
		template_.is_arg_required_ = required;
		return *this;
	}

	CommandArgParser::ArgWrapper& imgexc::CommandArgParser::ArgWrapper::RequiedParam(bool required)&
	{
		template_.is_param_required_ = required;
		return *this;
	}

	CommandArgParser::ArgWrapper& imgexc::CommandArgParser::ArgWrapper::Description(std::string description)&
	{
		template_.description_ = std::move(description);
		return *this;
	}

	void CommandArgParser::ArgWrapper::EndArg()&
	{
		parent_parser_.args_.push_back(std::move(template_));
		parent_parser_.arg_template_.reset(nullptr);
	}

	CommandArgParser::ArgWrapper::ArgWrapper(CommandArgParser& parser) : parent_parser_{ parser }
	{
	}

	CommandArgParser::ArgWrapper& CommandArgParser::BeginArg() &
	{
		arg_template_.reset(new ArgWrapper(*this));
		return (*arg_template_);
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