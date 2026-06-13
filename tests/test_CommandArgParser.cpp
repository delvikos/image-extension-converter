#include <gtest/gtest.h>
#include <image-extension-changer/command-arg-parser.hpp>

namespace imgexc
{
	class test_CommandArgParser : protected CommandArgParser, public ::testing::Test
	{
	public:
		bool TokenizeTest(std::string_view raw_string)
		{
			std::list<std::string> tokens;
			CommandArgParser::Parsed parsed;
			return CommandArgParser::Tokenize(raw_string, tokens, parsed);
		}
		std::list<std::string> GetTokens(std::string_view raw_string)
		{
			std::list<std::string> tokens;
			CommandArgParser::Parsed parsed;
			CommandArgParser::Tokenize(raw_string, tokens, parsed);
			return tokens;
		}

		void SetUpCopy()
		{
			BeginArg()
				.Label("zero")
				.Keys()
				.ParamAmount(2)
				.EndArg();

			BeginArg()
				.Label("help")
				.Keys({ "h", "help" })
				.Description("Help information")
				.EndArg();

			BeginArg()
				.Label("recursive")
				.Keys({ "r", "recursive" })
				.Description("Recursive modifier")
				.EndArg();

			BeginArg()
				.Label("delete")
				.Keys({ "d", "delete" })
				.Description("Delete original")
				.EndArg();
		}

		void SetUpInput()
		{
			BeginArg()
				.Label("input")
				.Keys({ "i", "input" })
				.ParamRequired()
				.ParamAmount(-1)
				.Description("Add input files")
				.EndArg();

			BeginArg()
				.Label("output")
				.Keys({ "o", "output" })
				.ParamRequired()
				.ParamAmount(1)
				.Description("Save directory")
				.EndArg();

				BeginArg()
				.Label("help")
				.Keys({ "h", "help" })
				.Description("Help information")
				.EndArg();

				BeginArg()
				.Label("test")
				.Keys({ "t" })
				.ParamRequired()
				.ParamAmount(2)
				.Description("Test")
				.EndArg();

				BeginArg()
					.Label("test2")
					.Keys({ "y" })
					.ParamAmount(2)
					.Description("Test")
					.EndArg();
		}
	};

#pragma region ARG_CREATION
	TEST_F(test_CommandArgParser, CreateArg_Positive)
	{
		BeginArg()
			.Label("output")
			.Keys({ "output", "o" })
			.ParamRequired()
			.Description("Path to output image file")
			.EndArg();

		BeginArg()
			.Label("zero")
			.Keys()
			.EndArg();

		BeginArg()
			.Label("zzzz")
			.Keys({ "zzzz", "z" })
			.ParamOptional()
			.ParamAmount(2)
			.EndArg();
	}

	TEST_F(test_CommandArgParser, CreateArg_Negative)
	{
		EXPECT_DEATH({
			BeginArg()
			.Label("")
			.Keys({})
			.Description("")
			.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.Keys({ "k" , "k" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.Keys({ "key" , "key" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.Keys({ "a" })
				.EndArg();
			BeginArg()
				.Label("arg1")
				.Keys({ "b" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.Keys({ "a" })
				.EndArg();
			 BeginArg()
				.Label("arg2")
				.Keys({ "a" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.Keys({ "key" })
				.EndArg();
			BeginArg()
				.Label("arg2")
				.Keys({ "key" })
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.Keys({})
				.EndArg();
			BeginArg()
				.Label("arg2")
				.Keys({})
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.ParamAmount(1)
				.ParamNotExist()
				.Keys({})
				.EndArg();
			BeginArg()
				.Label("arg2")
				.EndArg();
			}, "");

		EXPECT_DEATH({
			BeginArg()
				.Label("arg1")
				.ParamOptional()
				.ParamRequired()
				.Keys({})
				.EndArg();
			 BeginArg()
				.Label("arg2")
				.EndArg();
			}, "");
	}
#pragma endregion
#pragma region TOKENIZE
	TEST_F(test_CommandArgParser, Tokenize_Positive)
	{
		EXPECT_TRUE(TokenizeTest("-v"));
		EXPECT_TRUE(TokenizeTest("--help"));
		EXPECT_TRUE(TokenizeTest("-Vad"));
		EXPECT_TRUE(TokenizeTest("-a -f"));
		EXPECT_TRUE(TokenizeTest("-b --ca"));
		EXPECT_TRUE(TokenizeTest("--addf --bvb"));
		EXPECT_TRUE(TokenizeTest("-f a"));
		EXPECT_TRUE(TokenizeTest("-a a --vvd df"));
		EXPECT_TRUE(TokenizeTest("-i a b c d"));
		EXPECT_TRUE(TokenizeTest("a"));
		EXPECT_TRUE(TokenizeTest("asddf"));


		EXPECT_TRUE(TokenizeTest("--output \"C:\\Program Files\\App\"")) << "Quotes: \"";
		EXPECT_TRUE(TokenizeTest("-m 'hello world'")) << "Quotes: \'";
		EXPECT_TRUE(TokenizeTest("-m \'\'")) << "Key, Quotes, empty: \'";
		EXPECT_TRUE(TokenizeTest("-m \"\"")) << "Key, Quotes, empty: \'";
		EXPECT_TRUE(TokenizeTest("\"\"")) << "Quotes, empty: \"";
		EXPECT_TRUE(TokenizeTest("\'\'")) << "Quotes, empty: \'";

		EXPECT_TRUE(TokenizeTest("-a    -b       --c")) << "Multiple space";
		EXPECT_TRUE(TokenizeTest("")) << "Empty input";
		EXPECT_TRUE(TokenizeTest("   ")) << "Space input";
		EXPECT_TRUE(TokenizeTest("   -m \"abc\"   ")) << "Trailing spaces after quotes at the end";

		EXPECT_TRUE(TokenizeTest("-m \"abc\"")) << "Closing quote at the very end of the string";
	}

	TEST_F(test_CommandArgParser, Tokenize_Negative)
	{
		EXPECT_FALSE(TokenizeTest("-f \"unclosed string")) << "Unclosed quote \"";
		EXPECT_FALSE(TokenizeTest("-f \'unclosed string")) << "Unclosed quote \'";
		EXPECT_FALSE(TokenizeTest("--name \'wrong\"")) << "Different quotes \'\"";
		EXPECT_FALSE(TokenizeTest("--name \"wrong\'")) << "Different quotes \"\'";
		EXPECT_FALSE(TokenizeTest("-m \"hello'")) << "Different quotes \"\'";
		EXPECT_FALSE(TokenizeTest("-m 'hello\"")) << "Different quotes \"\'";

		EXPECT_FALSE(TokenizeTest("-f \"unclosed string")) << "Missing closing double quote";
		EXPECT_FALSE(TokenizeTest("--name 'wrong")) << "Missing closing single quote";
		EXPECT_FALSE(TokenizeTest("\"")) << "Single double quote character";
		EXPECT_FALSE(TokenizeTest("\'")) << "Single single quote character";

		EXPECT_FALSE(TokenizeTest("-m \"hello\"world")) << "Text attached";
		EXPECT_FALSE(TokenizeTest("'hello'world -v")) << "Text attached";
		EXPECT_FALSE(TokenizeTest("'hello'--world -v")) << "Text attached";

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
#pragma region PARSE
	TEST_F(test_CommandArgParser, ParseV1_Positive)
	{
		SetUpCopy();

		auto r1 =  Parse("--help");
		EXPECT_TRUE(r1.IsCorrect());
		EXPECT_TRUE(r1.HasArg("help"));
		EXPECT_EQ(r1.GetArgs().size(), 1);
		EXPECT_EQ(r1.GetArgs().front(), "help");
		EXPECT_EQ(r1.StatusCode(), 0);

		auto r2 =  Parse("file1.txt file2.txt");
		EXPECT_TRUE(r2.IsCorrect());
		EXPECT_TRUE(r2.HasArg("zero"));
		EXPECT_EQ(r2.GetArgs().size(), 1);
		EXPECT_EQ(r2.GetArgs().front(), "zero");
		EXPECT_EQ(r2.StatusCode(), 0);

		EXPECT_EQ(r2.Arg("zero")->size(), 2);
		EXPECT_EQ(r2.Arg("zero")->front(), "file1.txt");
		EXPECT_EQ(r2.Arg("zero")->back(), "file2.txt");

		auto r3 =  Parse("file1.txt file2.txt -rd");
		EXPECT_TRUE(r3.IsCorrect());
		EXPECT_EQ(r3.GetArgs().size(), 3);

		auto r4 =  Parse("file1.txt file2.txt --recursive --delete");
		EXPECT_TRUE(r4.IsCorrect());
		EXPECT_EQ(r4.GetArgs().size(), 3);
	}
	
	TEST_F(test_CommandArgParser, ParseV2_Positive)
	{
		SetUpInput();

		auto r2 =  Parse("-i img.png -o dir");
		ASSERT_TRUE(r2.IsCorrect());
		ASSERT_TRUE(r2.HasArg("input"));
		ASSERT_TRUE(r2.HasArg("output"));
		EXPECT_EQ(r2.GetArgs().size(), 2);
		EXPECT_EQ(r2.StatusCode(), 0);

		EXPECT_EQ(r2.Arg("input")->size(), 1);
		EXPECT_EQ(r2.Arg("output")->size(), 1);
		EXPECT_EQ(r2.Arg("input")->front(), "img.png");
		EXPECT_EQ(r2.Arg("output")->front(), "dir");


		auto r3 =  Parse("--input img1.webm img2.png img3.jpg -o dir");
		ASSERT_TRUE(r3.IsCorrect());
		ASSERT_TRUE(r3.HasArg("input"));
		ASSERT_TRUE(r3.HasArg("output"));
		EXPECT_EQ(r3.Arg("input")->size(), 3);
		EXPECT_EQ(r3.Arg("output")->size(), 1);

		auto r =  Parse("-h");
		ASSERT_TRUE(r.IsCorrect());
		EXPECT_TRUE(r.HasArg("help"));
		EXPECT_FALSE(r.HasArg("input"));
	}

	TEST_F(test_CommandArgParser, ParseMixedOrder_Positive)
	{
		SetUpInput();

		// Опции могут идти в разном порядке, вывод перед вводом
		auto r =  Parse("-o target_dir -i pic1.bmp pic2.tga");
		ASSERT_TRUE(r.IsCorrect());
		EXPECT_EQ(r.StatusCode(), 0);
		ASSERT_TRUE(r.HasArg("input"));
		ASSERT_TRUE(r.HasArg("output"));

		EXPECT_EQ(r.Arg("input")->size(), 2);
		EXPECT_EQ(r.Arg("input")->front(), "pic1.bmp");
		EXPECT_EQ(r.Arg("input")->back(), "pic2.tga");
		EXPECT_EQ(r.Arg("output")->front(), "target_dir");
	}

	TEST_F(test_CommandArgParser, ParseV1_Negative)
	{
		SetUpCopy();

		// "zero" (без ключа) строго ожидает 2 параметра. Передаем 3.
		auto r21 =  Parse("file1.txt file2.txt file3.txt");
		EXPECT_FALSE(r21.IsCorrect());

		// Ошибка: "zero" требует строго 2 параметра, но передан только 1
		auto r4 =  Parse("file1.txt");
		EXPECT_FALSE(r4.IsCorrect());
		EXPECT_NE(r4.StatusCode(), 0);

		// Ошибка: "zero" требует строго 2 параметра, но передано 4
		auto r5 =  Parse("file1.txt file2.txt file3.txt file4.txt");
		EXPECT_FALSE(r5.IsCorrect());
		EXPECT_NE(r5.StatusCode(), 0);

		// Ошибка: передается неизвестный флаг "-v" или "--verbose"
		auto r16 =  Parse("file1.txt file2.txt -v");
		EXPECT_FALSE(r16.IsCorrect());

		// Ошибка: неизвестный флаг идет перед позиционными аргументами
		auto r27 =  Parse("--invalid-flag file1.txt file2.txt");
		EXPECT_FALSE(r27.IsCorrect());

		// Ошибка: известный флаг разрывает позиционные параметры (если парсер не поддерживает reordering)
		auto r9 =  Parse("file1.txt --help file2.txt");
		EXPECT_FALSE(r9.IsCorrect());
	}

	TEST_F(test_CommandArgParser, ParseV2_Negative)
	{
		SetUpInput();

		// Ключ -i требует параметры, но они не переданы
		auto r1 =  Parse("-i");
		EXPECT_FALSE(r1.IsCorrect());
		EXPECT_NE(r1.StatusCode(), 0);

		// Ключ -o требует 1 параметр, но после него сразу идет другой ключ
		auto r2 =  Parse("-o -i img.png");
		EXPECT_FALSE(r2.IsCorrect());

		// -o ожидает ровно 1 параметр. Передаем 2.
		auto r3 =  Parse("-i img.png -o dir1 dir2");
		EXPECT_FALSE(r3.IsCorrect());

		// Передача неизвестного ключа типа --verbose или -x
		auto r =  Parse("-i img.png -x");
		EXPECT_FALSE(r.IsCorrect());
		EXPECT_NE(r.StatusCode(), 0);

		auto r99 = Parse("-t test test test");
		EXPECT_FALSE(r99.IsCorrect());

		auto r999 = Parse("-t test");
		EXPECT_FALSE(r999.IsCorrect());

		auto r88 = Parse("-y test test test");
		EXPECT_FALSE(r88.IsCorrect());

		auto r888 = Parse("-y test");
		EXPECT_FALSE(r888.IsCorrect());
	}

#pragma endregion

}