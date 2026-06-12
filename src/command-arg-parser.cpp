#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::Label(std::string label) {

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

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::Keys(std::initializer_list<std::string> key_list)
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
				if (!template_.has_short_key_) template_.keys_.push_front("");
				template_.has_short_key_ = true;

				// Check this arg's short keys
				assert(!template_.keys_.front().contains(it) && "imgexc::CommandArgParser::ArgWrapper::Keys() Arg has equal keys!");

				// Check other args' short keys
				assert(std::find_if(parent_parser_.arg_signatures_.begin(), parent_parser_.arg_signatures_.end(),
					[&](const auto& a) -> bool {
						if (!a.has_short_key_) return false;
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

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::RequiredArg(bool required)
	{
		template_.is_arg_required_ = required;
		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::HasParam(bool has_param, bool required = false)
	{
		template_.has_param_ = has_param;
		template_.is_param_required_ = required;
		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::Description(std::string description)
	{
		template_.description_ = std::move(description);
		return *this;
	}

	CommandArgParser& CommandArgParser::ArgWrapper::EndArg()
	{
		parent_parser_.arg_signatures_.push_back(std::move(template_));
		parent_parser_.arg_signatures_.shrink_to_fit();
		return parent_parser_;
	}

	CommandArgParser::ArgWrapper::ArgWrapper(CommandArgParser& parser) : parent_parser_{ parser }
	{
	}

	CommandArgParser::ArgWrapper CommandArgParser::BeginArg()&
	{
		return ArgWrapper(*this);
	}

	CommandArgParser::Parsed CommandArgParser::Parse(int argc, char** argv)&
	{
		std::string input_string;

		if (argv != nullptr)
		{
			for (int i{ 0 }; i < argc; ++i)
			{
				if (argv[i] == nullptr) continue;

				input_string.append(argv[i]);

				if (i + 1 < argc)
					input_string.append(" ");
			}
		}

		return Parse(input_string);
	}

	CommandArgParser::Parsed CommandArgParser::Parse(std::string input)&
	{
		Parsed parsed;
		std::list<std::string> tokens;

		if (Tokenize(input, tokens, parsed))
		{
			ParseImpl(tokens, parsed);
		}

		return parsed;
	}
#if 1 
	bool CommandArgParser::Tokenize(std::string_view raw, std::list<std::string>& tokens_out, Parsed& parsed)
	{
		if (raw.empty()) return true;

		std::list<std::string_view> tokens;

		// Space devision
		for (auto start{ raw.find_first_not_of(' ') }, end{ raw.find_first_of(' ', start) }; start != std::string_view::npos;)
		{
			auto str{ raw.substr(start, end - start) };
			if (str.empty()) break;

			start = raw.find_first_not_of(' ', end);
			end = raw.find_first_of(' ', start);
			tokens.push_back(str);
		}
		if (tokens.empty()) return true;
		//

		// Token building, process quotes
		bool quote_was_opened{ false };
		char quote_type{ '\'' };
		for (auto it{ tokens.begin() }, it_end{ tokens.end() }; it != it_end; ++it)
		{
			bool has_quote{ it->contains("\'") || it->contains("\"") };
			bool quote_openning_here{ false };
			bool quote_closing_here{ false };

			std::string_view this_token{ *it };

			if (has_quote)
			{
				// Valid varians: '/" - "aaaa / aaaa" / "aaaa" / "" / "aa'aa"
				// InValid variant: '/" "aa"aa / aa"aa / aa"aa" / . / "aaaa (openning quote was before) / aaaa" (there wasnot oppenint quote)
				if (this_token.starts_with('\'') || this_token.starts_with('\"'))
				{
					// process ["aaa (opennig quote was before)] case
					if (quote_was_opened)
					{
						parsed.status_code_ = 1;
						parsed.status_message_ = this_token;
						break;
					}
					//

					quote_type = (this_token.starts_with('\'') ? '\'' : '\"');
					quote_openning_here = true;
					quote_was_opened = true;
					this_token.remove_prefix(1);
				}

				if (quote_was_opened && this_token.ends_with(quote_type))
				{
					quote_closing_here = true;
					quote_was_opened = false;
					this_token.remove_suffix(1);
				}

				// process ["aa"aa], [aa"aa"], [aaaa" (there wasnot openning quote)] cases 
				if (this_token.contains(quote_type))
				{
					parsed.status_code_ = 1;
					parsed.status_message_ = this_token;
					break;
				}
			}

			// Add token
			if (!this_token.empty())
			{
				if (!quote_openning_here && (quote_was_opened || quote_closing_here)) // to prev token
				{
					if (tokens_out.empty()) tokens_out.push_back(std::string(this_token));
					else tokens_out.back().append(" ").append(std::string(this_token));
				}
				else // to new token
				{
					tokens_out.push_back(std::string(this_token));
				}
			}
			//
		}
		//

		// process ["aaa (no closing quote)] case
		if (quote_was_opened)
		{
			parsed.status_code_ = 2;
			if(tokens_out.empty())
				parsed.status_message_ = tokens.back();
			else
				parsed.status_message_ = tokens_out.back();
		}

		// process error cases
		if (parsed.status_code_ != 0)
		{
			tokens_out.clear();
			return false;
		}
		//

		return true;
	}
#endif
#if 0 
	// Second
	bool CommandArgParser::Tokenize(std::string_view raw, std::list<std::string>& tokens_out, Parsed& parsed)
	{
		if (raw.empty()) return true;

		std::string token;

		bool quote_mode{ false };
		char quote_type{ '\'' };
		int token_start{ -1 }, token_end{ -1 };
		for (int i{ 0 }; i < raw.size(); ++i)
		{
			if (raw[i] != ' ' && token_start < 0) token_start = i;
			// ...

		}


		return false;
	}
#endif

	//////////////////////
	bool CommandArgParser::ParseImpl(const std::list<std::string>& tokens_in, Parsed& parsed)
	{
		bool processing_arg{ false };

		for (auto it{ tokens_in.begin() }, it_end{ tokens_in.end() }; it != it_end; ++it)
		{
			std::string_view token{ *it };
			if (processing_arg) // process another arg params
			{

			}
			else if(token.starts_with('-')) // process arg
			{
				bool long_key{ token.starts_with("--") };
				bool multiple_short_key{ false };
				if(long_key) token.remove_prefix(2);
				else token.remove_prefix(1);

				std::vector<ArgTemplate>::iterator arg;

				if (long_key) // find arg with long key
				{
					arg = std::find_if(arg_signatures_.begin(), arg_signatures_.end(),
						[&](const auto& a)->bool {
							if (a.has_short_key_ && (a.keys_.size() == 1)) return false;

							if(a.has_short_key_) return (std::find(++a.keys_.begin(), a.keys_.end(), std::string(token)) != a.keys_.end());
							else return (std::find(a.keys_.begin(), a.keys_.end(), std::string(token)) != a.keys_.end());
						});
				}
				else // find arg with short key
				{
					/// process multiple

					arg = std::find_if(arg_signatures_.begin(), arg_signatures_.end(),
						[&](const auto& a)->bool {
							if (!a.has_short_key_) return false;
							else return (a.keys_.front().contains("f")); ///
						});
				}

				if (arg == arg_signatures_.end()) // err unknown key
				{
					parsed.status_code_ = 3;
					parsed.status_message_ = token.data();
				}

			}
		}

		return false;
	}
	/////////////////



}