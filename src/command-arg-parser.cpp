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
		// We can accept arg with empty keys for cases: copy "input" "output" - first zero key arg
		//assert(static_cast<bool>(key_list.size()) && "imgexc::CommandArgParser::ArgWrapper::Keys() No keys!");

		// Check other zero key arg. There must be only one.
		if (key_list.empty())
		{
			// Check other args' long keys
			assert(std::find_if(parent_parser_.arg_signatures_.begin(), parent_parser_.arg_signatures_.end(),
				[&](const auto& a) -> bool
				{
					return a.keys_.empty();
				})
				== parent_parser_.arg_signatures_.end()
				&& "imgexc::CommandArgParser::ArgWrapper::Keys(): Arg with no keys already exists!");
		}
		//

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
					&& "imgexc::CommandArgParser::ArgWrapper::Keys(): Arg with this key already exists!");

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
					&& "imgexc::CommandArgParser::ArgWrapper::Keys(): Arg with this key already exists!");

				template_.keys_.push_back(it);
			}
		}

		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::Keys()
	{
		return Keys({});
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::ParamRequired()
	{
		assert(template_.param_amount_ != 0 && "ParamRequired() called at arg with no params!");
		assert(!called_ParamRequired_ParamOptional_ && "ParamRequired() and ParamOptional() called at same arg!");
		called_ParamRequired_ParamOptional_ = true;

		if (template_.param_amount_ == -2) template_.param_amount_ = -1;
		template_.is_param_required_ = true;
		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::ParamOptional()
	{
		assert(template_.param_amount_ != 0 && "ParamOptional() called at arg with no params!");
		assert(!called_ParamRequired_ParamOptional_ && "ParamRequired() and ParamOptional() called at same arg!");
		called_ParamRequired_ParamOptional_ = true;

		if (template_.param_amount_ == -2) template_.param_amount_ = -1;
		template_.is_param_required_ = false;
		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::ParamNotExist()
	{
		assert(!called_ParamNotExist_ParamAmount_ && "ParamNotExist() and ParamAmount(int) called at same arg!");
		assert(!called_ParamRequired_ParamOptional_ && "ParamRequired() or ParamOptional() called at arg with no params!");
		called_ParamNotExist_ParamAmount_ = true;

		template_.param_amount_ = 0;
		template_.is_param_required_ = false;
		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::ParamAmount(int amount)
	{
		if (amount < -1) amount = 0;

		assert(!called_ParamNotExist_ParamAmount_ && "ParamNotExist() and ParamAmount(int) called at same arg!");
		assert(!(called_ParamRequired_ParamOptional_ && amount == 0) && "ParamRequired() or ParamOptional() called at arg with no params!");
		called_ParamNotExist_ParamAmount_ = true;

		template_.param_amount_ = amount;
		return *this;
	}

	CommandArgParser::ArgWrapper& CommandArgParser::ArgWrapper::Description(std::string description)
	{
		template_.description_ = std::move(description);
		return *this;
	}

	CommandArgParser& CommandArgParser::ArgWrapper::EndArg()
	{
		assert(!template_.label_.empty() && "Arg has no label!");
		if (template_.param_amount_ == -2) template_.param_amount_ = 0;
		parent_parser_.arg_signatures_.push_back(std::move(template_));

		parent_parser_.arg_signatures_.shrink_to_fit();

		std::string description;

		for (auto& it : parent_parser_.arg_signatures_)
		{
			// Key process
			if (it.keys_.empty()) continue;

			bool first_key{ true };
			for (auto s{ it.keys_.begin() }, s_end{ it.keys_.end() }; s != s_end; ++s)
			{
				if (s == it.keys_.begin() && it.has_short_key_)
				{
					auto size{ it.keys_.front().size() };
					for (int i{ 0 }; i < size; ++i)
					{
						if (!first_key) description.append(", ");
						description.append(std::format("-{}", it.keys_.front()[i]));

						first_key = false;
					}
				}
				else
				{
					if (!first_key) description.append(", ");
					description.append(std::format("--{}", *s));

					first_key = false;
				}
			}

			// Arg description
			if(!it.description_.empty()) description.append(std::format(":\n   {}\n", it.description_));
			else description.append("\n");
			//
		}

		parent_parser_.description_ = std::move(description);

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
			// Skip first - it command name
			for (int i{ 1 }; i < argc; ++i)
			{
				if (argv[i] == nullptr) continue;

				input_string.append(argv[i]);

				if (i + 1 < argc)
					input_string.append(" ");
			}
		}

		return Parse(std::move(input_string));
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
		std::vector<std::pair<std::string,std::vector<ArgTemplate>::iterator>> processed_args;
		{
			bool is_multiple{ false };
			bool is_miltiple_first_key{ false };

			auto outer_index{ tokens_in.begin() }, outer_index_end{ tokens_in.end() };
			int inner_index{ 0 };

			// Add zero-key arg (if we have it) if we get first params or nothing
			if (tokens_in.empty() || tokens_in.front().front() != '-')
			{
				auto arg_zero = std::find_if(arg_signatures_.begin(), arg_signatures_.end(),[&](const auto& a)->bool{return a.keys_.empty();});

				if (arg_zero != arg_signatures_.end())
				{
					parsed.args_.push_back({ arg_zero->label_ });
					processed_args.push_back(std::make_pair(arg_zero->label_, arg_zero));
				}
			}
			//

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
						is_miltiple_first_key = { is_multiple && inner_index == 0 };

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
					if (std::find_if(parsed.args_.begin(), parsed.args_.end(), [&](const auto& a)->bool {return a.front() == arg_current->label_;}) != parsed.args_.end())
					{
						parsed.status_code_ = 8;
						parsed.status_message_ = std::string(current_token);
						parsed.args_.clear();
						return false;
					}
					//

					//// Add arg
					parsed.args_.push_back({ arg_current->label_ });
					// process err: other key in multiple key can accept param
					if (is_multiple && !is_miltiple_first_key && static_cast<bool>(arg_current->param_amount_) && static_cast<bool>(processed_args.back().second->param_amount_))
					{
						parsed.status_code_ = 7;
						parsed.status_message_ = std::string(current_token);
						parsed.args_.clear();
						return false;
					}
					//
					processed_args.push_back(std::make_pair(std::string(key_current), arg_current));
					////
				}
				else
				{
					if (!parsed.args_.empty())
					{
						parsed.args_.back().push_back(std::string(current_token));
					}
					else
					{
						parsed.status_code_ = 6;
						parsed.status_message_ = std::string(current_token);
						parsed.args_.clear();
						return false;
					}
				}

				// Next step
				if (is_multiple && ((inner_index + 2) < current_token.size()))
				{
					++inner_index;
				}
				else
				{
					inner_index = 0;
					++outer_index;
				}
				//
			}
		}
		
		{
			// Check arg params

			auto it_processed{ processed_args.begin() };
			auto it_processed_end{ processed_args.end() };
			auto it_parsed{ parsed.args_.begin() };
			auto it_parsed_end{ parsed.args_.end() };

			while (it_processed != it_processed_end || it_parsed != it_parsed_end)
			{
				auto signature{ (*(it_processed->second)) };
				int amount_need{ signature.param_amount_ };
				int amount_got(	it_parsed->size() - 1);

				// skip if we get 0 params and params are optional, else check param amount
				if (amount_got == 0 && !signature.is_param_required_)
				{
					++it_processed;
					++it_parsed;
					continue;
				}
				else
				{
					// Got < then need
					if ((amount_got == 0) || (amount_got < amount_need))
					{
						parsed.status_code_ = 4;
						parsed.status_message_ = it_processed->first;
						parsed.args_.clear();
						return false;
					}
					// Got > then need
					else if ((amount_need != -1) && (amount_got > amount_need))
					{
						parsed.status_code_ = 6;
						parsed.status_message_ = it_parsed->back();
						parsed.args_.clear();
						return false;
					}
					//
				}

				++it_processed;
				++it_parsed;
			}
			//
		}

		parsed.args_.shrink_to_fit();
		parsed.status_message_ = "ok!";
		return true;
	}

	bool CommandArgParser::Parsed::HasArg(const std::string& label)
	{
		return (std::find_if(args_.begin(), args_.end(),
			[&](const auto& a)->bool
			{
				return a.front() == label;
			}) != args_.end());
	}
	
	std::optional<std::list<std::string>> CommandArgParser::Parsed::Arg(const std::string& label)
	{
		auto arg{ std::find_if(args_.begin(), args_.end(),
			[&](const auto& a)->bool
			{
				return a.front() == label;
			}) };
		if (arg != args_.end() && arg->size() != 1)return std::list<std::string>((++arg->begin()), arg->end());
		else return std::nullopt;
	}

	std::vector<std::string> CommandArgParser::Parsed::GetArgs()
	{
		std::vector<std::string> container;
		container.reserve(args_.size());

		for (auto& it : args_)
		{
			container.push_back(it.front());
		}
		return container;
	}

	bool CommandArgParser::Parsed::IsCorrect()
	{
		return status_code_ == 0;
	}

	int CommandArgParser::Parsed::StatusCode()
	{
		return status_code_;
	}

	std::string CommandArgParser::Parsed::StatusMessage()
	{
		return status_message_;
	}
	
	std::string imgexc::CommandArgParser::GetArgsDescription()&
	{
		return description_;
	}
}