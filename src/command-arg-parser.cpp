#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	CommandArgParser::ArgWrapper& imgexc::CommandArgParser::ArgWrapper::Label(std::string label)& {

		// Check other arg labels
		assert(std::find_if(parent_parser_.arg_signatures_.begin(), parent_parser_.arg_signatures_.end(),
			[&](const auto& a) -> bool {
				return a.label_ == label;
			})
			== parent_parser_.arg_signatures_.end()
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
				assert(std::find_if(parent_parser_.arg_signatures_.begin(), parent_parser_.arg_signatures_.end(),
					[&](const auto& a) -> bool {
						if (!a.has_short_key) return false;
						return a.keys_.front().contains(it);
					})
					== parent_parser_.arg_signatures_.end()
					&& "imgexc::CommandArgParser::ArgWrapper::Label(): Arg with this key already exists!");

				template_.keys_.front() += it;
			}
			// Process long key
			else
			{
				// Check this arg's long keys
				assert(std::find(template_.keys_.begin(), template_.keys_.end(), it) == template_.keys_.end() && "imgexc::CommandArgParser::ArgWrapper::Keys() Arg has equal keys!");

				// Check other args' long keys
				assert(std::find_if(parent_parser_.arg_signatures_.begin(), parent_parser_.arg_signatures_.end(), 
					[&](const auto& a) -> bool
					{
						return (std::find(a.keys_.begin(), a.keys_.end(), it) != a.keys_.end());
					}) 
					== parent_parser_.arg_signatures_.end() 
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
		parent_parser_.arg_signatures_.push_back(std::move(template_));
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

	bool CommandArgParser::ProcessArgs(std::string input)&
	{
		std::list<std::string> tokens;
		if (!Tokenize(input, tokens)) return false;

		return ProcessArgs_impl(std::move(tokens));
	}

	bool CommandArgParser::ProcessArgs(int argc, char** argv)&
	{


		return false;
	}

	std::optional<std::reference_wrapper<const CommandArgParser::ArgContainer>> CommandArgParser::GetParams(std::string arg_label)&
	{
		auto it{ arg_parsed_.find(arg_label) };
		if (!correct_parsed_ || it == arg_parsed_.end()) return std::nullopt;
		else return std::cref(it->second);
	}

	bool imgexc::CommandArgParser::Tokenize(std::string_view raw_string, std::list<std::string>& tokens)&
	{
		if (raw_string.empty())	return true;

		for (std::string::size_type first{ raw_string.find_first_not_of(' ') }; first != std::string::npos;)
		{
			std::string::size_type second{};
			std::string token;
			// Process quotes
			bool quotes{ false };
			if (raw_string[first] == '\"')
			{
				second = raw_string.find_first_of('\"', first + 1);

				if (second == std::string::npos)
				{
					error_message_ = std::format("caution: \" was expected. ({})", raw_string.substr(first));
					return false;
				}

				quotes = true;
			}
			else if (raw_string[first] == '\'')
			{
				second = raw_string.find_first_of('\'', first + 1);
				if (second == std::string::npos)
				{
					error_message_ = std::format("caution: \' was expected. ({})", raw_string.substr(first));
					return false;
				}

				quotes = true;
			}
			//

			if (quotes)
			{
				// Skip quotes, adds zero string no symbols between quotes
				token = raw_string.substr(first + 1, second - first - 1);

				///////!!!!!!!!!!!!
				// Step and check attached variant: "fadf"asdas || "asdas"-v
				if (raw_string.size() >= second && raw_string[second+1] != ' ')
				{
					error_message_ = std::format("caution: attached arg/param ({})", raw_string.substr(first));
					return false;
				}
				second = raw_string.find_first_of(' ', second);
				////////////!
			}
			else
			{
				second = raw_string.find_first_of(' ', first + 1);
				if (second == std::string::npos) second = raw_string.size();

				token = std::string(raw_string.substr(first, second - first));
				if (token.contains("\'\""))
				{
					error_message_ = std::format("caution: quote within arg/param. ({})", token);
					return false;
				}
			}

			tokens.push_back(token);

			first = raw_string.find_first_not_of(' ', second);
		}

		return true;
	}

	bool CommandArgParser::ProcessArgs_impl(std::list<std::string>&& lexems)
	{




		correct_parsed_ = true;
		return true;
	}
}