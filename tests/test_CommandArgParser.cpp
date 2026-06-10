#include <gtest/gtest.h>
#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	class test_CommandArgParser : public ::testing::Test
	{
	public:
		imgexc::CommandArgParser parser;
		std::list<CommandArgParser::ArgTemplate>& GetArgs()
		{
			return parser.arg_signatures_;
		}
		bool Tokenize(std::string_view raw_string)
		{
			std::list<std::string> tokens;
			return parser.Tokenize(raw_string, tokens);
		}
	};

#pragma region ARG_CREATION
	// Тест 1: Проверка цепочки вызовов по умолчанию (базовый случай)
	TEST_F(test_CommandArgParser, CreateArg)
	{
		parser.BeginArg()
			.Label("help")
			.Keys({ "help", "h" })
			.EndArg();

		// Проверяем, что шаблон успешно добавился в список args_
		ASSERT_EQ(GetArgs().size(), 1);

		const auto& arg = GetArgs().front();
		EXPECT_EQ(arg.label_, "help");
		EXPECT_EQ(arg.keys_.size(), 2) << "Arg: keys number error!";
		EXPECT_EQ(arg.keys_.back(), "help") << "Arg: wrong key sequence!";
		EXPECT_EQ(arg.keys_.front(), "h") << "Arg: wrong key sequence!";
		EXPECT_FALSE(arg.is_arg_required_);
		EXPECT_FALSE(arg.is_param_required_);
		EXPECT_EQ(arg.description_, "");
	}

	// Тест 2: Проверка полной настройки всех полей шаблона
	TEST_F(test_CommandArgParser, CreateFullConfiguredArg)
	{
		parser.BeginArg()
			.Label("output")
			.Keys({ "output", "o" })
			.RequiredArg(true)
			.RequiedParam(true)
			.Description("Path to output image file")
			.EndArg();

		ASSERT_EQ(GetArgs().size(), 1);

		const auto& arg = GetArgs().front();
		EXPECT_EQ(arg.label_, "output") << "Arg: name error!";
		EXPECT_TRUE(arg.is_arg_required_) << "Arg: arg_requied error!";
		EXPECT_TRUE(arg.is_param_required_) << "Arg: param_requied error!";
		EXPECT_EQ(arg.description_, "Path to output image file") << "Arg: description error!";
	}

	// Тест 3: Проверка добавления нескольких аргументов подряд
	TEST_F(test_CommandArgParser, CreateMultipleArgs)
	{
		parser.BeginArg()
			.Label("input")
			.Keys({ "input" })
			.RequiredArg(true)
			.EndArg();

		parser.BeginArg()
			.Label("verbose")
			.Keys({ "verbose", "v" })
			.EndArg();

		ASSERT_EQ(GetArgs().size(), 2);

		auto it = GetArgs().begin();
		EXPECT_EQ(it->label_, "input");

		std::advance(it, 1);
		EXPECT_EQ(it->label_, "verbose");
	}

	// Тест 4: Проверка поведения при пустых значениях
	TEST_F(test_CommandArgParser, CreateArgWithEmptyValues)
	{
		ASSERT_DEATH({
		parser.BeginArg()
			.Label("")
			.Keys({})
			.Description("")
			.EndArg();
			}, "");
	}

	// Тест 5: Одинаковые короткие ключи в аргументе.
	TEST_F(test_CommandArgParser, CreateEqualShortKeyArg)
	{
		ASSERT_DEATH({
		parser.BeginArg()
			.Label("arg1")
			.Keys({ "k" , "k" })
			.EndArg();
			}, "");
	}

	// Тест 6: Одинаковые длинные ключи в аргументе.
	TEST_F(test_CommandArgParser, CreateEqualLongKeyArg)
	{
		ASSERT_DEATH({
		parser.BeginArg()
			.Label("arg1")
			.Keys({ "key" , "key" })
			.EndArg();
			}, "");
	}

	// Тест 7: Одинаковые имена у аргументов.
	TEST_F(test_CommandArgParser, CreateEqualLabelArgs)
	{
		ASSERT_DEATH({
		parser.BeginArg()
			.Label("arg1")
			.Keys({ "a" })
			.EndArg();
		parser.BeginArg()
			.Label("arg1")
			.Keys({ "b" })
			.EndArg();
			}, "");
	}

	// Тест 8: Одинаковые короткие ключи в аргументах.
	TEST_F(test_CommandArgParser, CreateEqualShortKeyArgs)
	{
		ASSERT_DEATH({
		parser.BeginArg()
			.Label("arg1")
			.Keys({ "a" })
			.EndArg();
		parser.BeginArg()
			.Label("arg2")
			.Keys({ "a" })
			.EndArg();
			}, "");
	}

	// Тест 9: Одинаковые длинные ключи в аргументах.
	TEST_F(test_CommandArgParser, CreateEqualLongKeyArgs)
	{
		ASSERT_DEATH({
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
	TEST_F(test_CommandArgParser, TokenizeCorrect)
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

	TEST_F(test_CommandArgParser, TokenizeInCorrect)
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

		EXPECT_FALSE(Tokenize("-he'llo")) << "Quote within";
		EXPECT_FALSE(Tokenize("he'llo")) << "Quote within";
		EXPECT_FALSE(Tokenize("--he'llo")) << "Quote within";
		EXPECT_FALSE(Tokenize("-he\"llo")) << "Quote within";
		EXPECT_FALSE(Tokenize("asd he'llo")) << "Quote within";
		EXPECT_FALSE(Tokenize("asdf he\"llo")) << "Quote within";
	}
#pragma endregion
}