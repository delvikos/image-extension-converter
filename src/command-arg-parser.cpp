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

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::HasParam(bool has_param, bool required)
	{
		template_.has_param_ = has_param;
		template_.is_param_required_ = (has_param && required);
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
			if (tokens_out.empty())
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

	bool CommandArgParser::ParseImpl(const std::list<std::string>& tokens_in, Parsed& parsed)
	{
		std::list<std::vector<ArgTemplate>::iterator> processed_args;
		{
			bool is_multiple{ false };

			auto outer_index{ tokens_in.begin() }, outer_index_end{ tokens_in.end() };
			int inner_index{ 0 };

			std::vector<std::list<std::string>>::reverse_iterator last_arg_with_param_container{ parsed.args_.rend() };

			while (outer_index != outer_index_end)
			{
				std::string_view current_token{ *outer_index };

				// Check key / param token is
				bool is_key{ current_token.starts_with("-") && !current_token.contains(" ") };
				//

				if (is_key)
				{
					std::vector<ArgTemplate>::iterator arg_current{ arg_signatures_.end() };
					std::string_view key_current;

					if (current_token.starts_with("--"))	// long key
					{
						key_current = current_token.substr(2);
						is_multiple = false;

						if (key_current.empty()) arg_current = arg_signatures_.end();
						else
							arg_current = std::find_if(arg_signatures_.begin(), arg_signatures_.end(),
								[&](const auto& a)->bool {
									if (a.has_short_key_ && (a.keys_.size() == 1)) return false;

									if (a.has_short_key_) return (std::find(++a.keys_.begin(), a.keys_.end(), std::string(key_current)) != a.keys_.end());
									else return (std::find(a.keys_.begin(), a.keys_.end(), std::string(key_current)) != a.keys_.end());
								});
					}
					else									// short key / keys
					{
						key_current = current_token.substr(1 + inner_index, 1);
						is_multiple = (current_token.size() > 2);

						if (key_current.empty()) arg_current = arg_signatures_.end();
						else
							arg_current = std::find_if(arg_signatures_.begin(), arg_signatures_.end(),
								[&](const auto& a)->bool {
									if (!a.has_short_key_) return false;
									else return (a.keys_.front().contains(key_current));
								});
					}

					// process err: unkown key
					if (arg_current == arg_signatures_.end())
					{
						parsed.status_code_ = 3;
						parsed.status_message_ = std::string(key_current);
						parsed.args_.clear();
						return false;
					}
					//

					// process err: same arg key duplication
					if (std::find_if(parsed.args_.begin(), parsed.args_.end(), [&](const auto& a)->bool{return a.front() == arg_current->label_;}) != parsed.args_.end())
					{
						parsed.status_code_ = 8;
						parsed.status_message_ = std::string(current_token);
						parsed.args_.clear();
						return false;
					}
					//

					// Add arg
					parsed.args_.push_back({ arg_current->label_ });
					last_arg_with_param_container = parsed.args_.rend();
					processed_args.push_back(arg_current);
					//

					// process err: other key in multiple key can accept param
					if (arg_current->has_param_ && is_multiple && last_arg_with_param_container != parsed.args_.rbegin())
					{
						parsed.status_code_ = 7;
						parsed.status_message_ = std::string(current_token);
						parsed.args_.clear();
						return false;
					}
					else if (arg_current->has_param_)
					{
						last_arg_with_param_container = parsed.args_.rbegin();
					}
					//
				}
				else
				{
					if (last_arg_with_param_container != parsed.args_.rend())
					{
						last_arg_with_param_container->push_back(std::string(current_token));
					}
					else
					{
						parsed.status_code_ = 6;
						parsed.status_message_ = std::string(current_token);
						parsed.args_.clear();
						return false;
					}
				}

				if (is_multiple) ++inner_index;
				else
				{
					inner_index = 0;
					++outer_index;
				}
			}
		}

		{
			// Check arg params
			int i{ 0 };
			for (auto it{ processed_args.begin() }, it_end{ processed_args.end() }; it != it_end; ++it)
			{
				// If arg has unwanted param
				if (!(*(*it)).has_param_ && parsed.args_.operator[](i).size() > 1)
				{
					parsed.status_code_ = 6;
					parsed.status_message_ = *(++parsed.args_.operator[](i).begin());
					parsed.args_.clear();
					return false;
				}
				//

				// If arg has not required param
				if ((*(*it)).is_param_required_ && parsed.args_.operator[](i).size() == 1)
				{
					parsed.status_code_ = 4;
					parsed.status_message_ = *(parsed.args_.operator[](i).begin());
					parsed.args_.clear();
					return false;
				}
				//
				++i;
			}
			//

			// Check for required keys
			for (auto it{ arg_signatures_.begin() }, it_end{ arg_signatures_.end() }; it != it_end; ++it)
			{
				if (it->is_arg_required_ && std::find_if(processed_args.begin(), processed_args.end(),
					[&](const auto& a)->bool
					{
						return a->label_ == it->label_;
					})
					== processed_args.end())
				{
					parsed.status_code_ = 4;
					parsed.status_message_ = it->label_;
					parsed.args_.clear();
					return false;
				}

			}
			// 
		}
		parsed.args_.shrink_to_fit();
		parsed.status_message_ = "ok!";
		return true;
	}

	bool CommandArgParser::Parsed::HasArg(const std::string& label) const
	{
		return (std::find_if(args_.begin(), args_.end(),
			[&](const auto& a)->bool
			{
				return a.front() == label;
			}) != args_.end());
	}
	
	std::optional<std::list<std::string>> CommandArgParser::Parsed::Arg(const std::string& label) const
	{
		auto arg{ std::find_if(args_.begin(), args_.end(),
			[&](const auto& a)->bool
			{
				return a.front() == label;
			}) };
		if (arg != args_.end()) return std::list<std::string>((++arg->begin()), arg->end()); // cut first. there is arg label.
		else return std::nullopt;
	}

	bool CommandArgParser::Parsed::IsCorrect() const
	{
		return status_code_ == 0;
	}

	int CommandArgParser::Parsed::StatusCode() const
	{
		return status_code_;
	}

	std::string CommandArgParser::Parsed::StatusMessage() const
	{
		return status_message_;
	}

}