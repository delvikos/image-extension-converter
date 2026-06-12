#include <gtest/gtest.h>
#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	class test_CommandArgParser : public ::testing::Test
	{
	public:
		imgexc::CommandArgParser parser;
		std::vector<CommandArgParser::ArgTemplate>& GetArgs()
		{
			return parser.arg_signatures_;
		}
		bool Tokenize(std::string_view raw_string)
		{
			std::list<std::string> tokens;
			CommandArgParser::Parsed parsed;
			return parser.Tokenize(raw_string, tokens, parsed);
		}
		std::list<std::string> GetTokens(std::string_view raw_string)
		{
			std::list<std::string> tokens;
			CommandArgParser::Parsed parsed;
			parser.Tokenize(raw_string, tokens, parsed);
			return tokens;
		}
	};

#pragma region ARG_CREATION
	TEST_F(test_CommandArgParser, CreateArgPositive)
	{
		parser.BeginArg()
			.Label("output")
			.Keys({ "output", "o" })
			.RequiredArg(true)
			.HasParam(true)
			.Description("Path to output image file")
			.EndArg();

		ASSERT_EQ(GetArgs().size(), 1);

		const auto& arg = GetArgs().front();
		EXPECT_EQ(arg.label_, "output") << "Arg: name error!";
		EXPECT_TRUE(arg.is_arg_required_) << "Arg: arg_requied error!";
		EXPECT_TRUE(arg.is_param_required_) << "Arg: param_requied error!";
		EXPECT_EQ(arg.description_, "Path to output image file") << "Arg: description error!";
	}

	TEST_F(test_CommandArgParser, CreateArgNegative)
	{
		EXPECT_DEATH({
		parser.BeginArg()
			.Label("")
			.Keys({})
			.Description("")
			.EndArg();
			}, "");

		EXPECT_DEATH({
			parser.BeginArg()
				.Label("arg1")
				.Keys({ "k" , "k" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			parser.BeginArg()
				.Label("arg1")
				.Keys({ "key" , "key" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			parser.BeginArg()
				.Label("arg1")
				.Keys({ "a" })
				.EndArg();
			parser.BeginArg()
				.Label("arg1")
				.Keys({ "b" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			parser.BeginArg()
				.Label("arg1")
				.Keys({ "a" })
				.EndArg();
			parser.BeginArg()
				.Label("arg2")
				.Keys({ "a" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			parser.BeginArg()
				.Label("arg1")
				.Keys({ "key" })
				.EndArg();
			parser.BeginArg()
				.Label("arg2")
				.Keys({ "key" })
				.EndArg();
			}, "");
	}
#pragma endregion ARG_CREATION
#pragma region TOKENIZE
	TEST_F(test_CommandArgParser, TokenizePositive)
	{
		EXPECT_TRUE(Tokenize("-v"));
		EXPECT_TRUE(Tokenize("--help"));
		EXPECT_TRUE(Tokenize("-Vad"));
		EXPECT_TRUE(Tokenize("-a -f"));
		EXPECT_TRUE(Tokenize("-b --ca"));
		EXPECT_TRUE(Tokenize("--addf --bvb"));
		EXPECT_TRUE(Tokenize("-f a"));
		EXPECT_TRUE(Tokenize("-a a --vvd df"));
		EXPECT_TRUE(Tokenize("-i a b c d"));
		EXPECT_TRUE(Tokenize("a"));
		EXPECT_TRUE(Tokenize("asddf"));


		EXPECT_TRUE(Tokenize("--output \"C:\\Program Files\\App\"")) << "Quotes: \"";
		EXPECT_TRUE(Tokenize("-m 'hello world'")) << "Quotes: \'";
		EXPECT_TRUE(Tokenize("-m \'\'")) << "Key, Quotes, empty: \'";
		EXPECT_TRUE(Tokenize("-m \"\"")) << "Key, Quotes, empty: \'";
		EXPECT_TRUE(Tokenize("\"\"")) << "Quotes, empty: \"";
		EXPECT_TRUE(Tokenize("\'\'")) << "Quotes, empty: \'";

		EXPECT_TRUE(Tokenize("-a    -b       --c")) << "Multiple space";
		EXPECT_TRUE(Tokenize("")) << "Empty input";
		EXPECT_TRUE(Tokenize("   ")) << "Space input";
		EXPECT_TRUE(Tokenize("   -m \"abc\"   ")) << "Trailing spaces after quotes at the end";

		EXPECT_TRUE(Tokenize("-m \"abc\"")) << "Closing quote at the very end of the string";
	}

	TEST_F(test_CommandArgParser, TokenizeNegative)
	{
		EXPECT_FALSE(Tokenize("-f \"unclosed string")) << "Unclosed quote \"";
		EXPECT_FALSE(Tokenize("-f \'unclosed string")) << "Unclosed quote \'";
		EXPECT_FALSE(Tokenize("--name \'wrong\"")) << "Different quotes \'\"";
		EXPECT_FALSE(Tokenize("--name \"wrong\'")) << "Different quotes \"\'";
		EXPECT_FALSE(Tokenize("-m \"hello'")) << "Different quotes \"\'";
		EXPECT_FALSE(Tokenize("-m 'hello\"")) << "Different quotes \"\'";

		EXPECT_FALSE(Tokenize("-f \"unclosed string")) << "Missing closing double quote";
		EXPECT_FALSE(Tokenize("--name 'wrong")) << "Missing closing single quote";
		EXPECT_FALSE(Tokenize("\"")) << "Single double quote character";
		EXPECT_FALSE(Tokenize("\'")) << "Single single quote character";

		EXPECT_FALSE(Tokenize("-m \"hello\"world")) << "Text attached";
		EXPECT_FALSE(Tokenize("'hello'world -v")) << "Text attached";
		EXPECT_FALSE(Tokenize("'hello'--world -v")) << "Text attached";

		//EXPECT_FALSE(Tokenize("-he'llo")) << "Quote within";
		//EXPECT_FALSE(Tokenize("he'llo")) << "Quote within";
		//EXPECT_FALSE(Tokenize("--he'llo")) << "Quote within";
		//EXPECT_FALSE(Tokenize("-he\"llo")) << "Quote within";
		//EXPECT_FALSE(Tokenize("asd he'llo")) << "Quote within";
		//EXPECT_FALSE(Tokenize("asdf he\"llo")) << "Quote within";
	}

	TEST_F(test_CommandArgParser, TokensCorrectness)
	{
		EXPECT_EQ(GetTokens(""), std::list<std::string>({}));

		EXPECT_EQ(GetTokens("-v"), std::list<std::string>({ "-v" }));
		EXPECT_EQ(GetTokens("--help"), std::list<std::string>({ "--help" }));
		EXPECT_EQ(GetTokens("-Vad"), std::list<std::string>({ "-Vad" }));
		EXPECT_EQ(GetTokens("-a -f"), std::list<std::string>({ "-a","-f" }));
		EXPECT_EQ(GetTokens("-b --ca"), std::list<std::string>({ "-b", "--ca" }));
		EXPECT_EQ(GetTokens("--addf --bvb"), std::list<std::string>({ "--addf", "--bvb" }));
		EXPECT_EQ(GetTokens("-f a"), std::list<std::string>({ "-f", "a" }));
		EXPECT_EQ(GetTokens("-a a --vvd df"), std::list<std::string>({ "-a", "a", "--vvd", "df" }));
		EXPECT_EQ(GetTokens("-i a b c d"), std::list<std::string>({ "-i", "a", "b", "c", "d" }));
		EXPECT_EQ(GetTokens("a"), std::list<std::string>({ "a" }));
		EXPECT_EQ(GetTokens("asddf"), std::list<std::string>({ "asddf" }));

		EXPECT_EQ(GetTokens("--output \"C:\\Program Files\\App\""), std::list<std::string>({ "--output", "C:\\Program Files\\App" }));
		EXPECT_EQ(GetTokens("-m 'hello world'"), std::list<std::string>({ "-m", "hello world" }));
		EXPECT_EQ(GetTokens("-m \'\'"), std::list<std::string>({ "-m" }));
		EXPECT_EQ(GetTokens("-m \"\""), std::list<std::string>({ "-m" }));
		EXPECT_EQ(GetTokens("\"\""), std::list<std::string>({  }));
		EXPECT_EQ(GetTokens("\'\'"), std::list<std::string>({  }));

		EXPECT_EQ(GetTokens("-a    -b       --c"), std::list<std::string>({ "-a", "-b", "--c" }));
		EXPECT_EQ(GetTokens(""), std::list<std::string>({  }));
		EXPECT_EQ(GetTokens("   "), std::list<std::string>({  }));
		EXPECT_EQ(GetTokens("   -m \"abc\"   "), std::list<std::string>({ "-m", "abc" }));

		EXPECT_EQ(GetTokens("-m \"abc\""), std::list<std::string>({ "-m", "abc" }));
	}
#pragma endregion
}