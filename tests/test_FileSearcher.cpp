#include <gtest/gtest.h>
#include <core/FileSearcher.hpp>
#include <vector>
#include <string>

namespace imgexc
{

class test_FileSearcher : public ::testing::Test
{

};
#if 0
// Тесты функции Find

TEST_F(test_FileSearcher, Find_SingleFileExists_ReturnsPath)
{
    std::vector<std::string> inputs = { "../../../CMakeLists.txt" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    ASSERT_TRUE(result.has_value()) << "1";
    EXPECT_EQ(static_cast<int>(result.value().size()), 1) << "2";
}

TEST_F(test_FileSearcher, Find_NonExistentFile_ReturnsError)
{
    std::vector<std::string> inputs = { "../../../nonexistent_file_xyz.txt" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_FALSE(result.has_value()) << "Ожидалась ошибка при поиске несуществующего файла";
    EXPECT_EQ(result.error(), 1) << "Ожидался код ошибки 1 для несуществующего файла";
}

TEST_F(test_FileSearcher, Find_DuplicateFiles_ReturnsError)
{
    std::vector<std::string> inputs = { "../../../CMakeLists.txt", "../../../CMakeLists.txt" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_FALSE(result.has_value()) << "Ожидалась ошибка при поиске дубликата";
    EXPECT_EQ(static_cast<int>(result.error()), 2) << "Ожидался код ошибки 2 для дубликата файла";
}

TEST_F(test_FileSearcher, Find_MultipleFilesExists_ReturnsAllPaths)
{
    std::vector<std::string> inputs = { "../../../CMakeLists.txt", "../../../README.md" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при поиске существующих файлов";
    ASSERT_EQ(result.value().size(), 2) << "Ожидалось две найденных строки";
}

TEST_F(test_FileSearcher, Find_EmptyRange_ReturnsEmptyVector)
{
    std::vector<std::string> inputs = { };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при пустом диапазоне";
    EXPECT_EQ(result.value().size(), 0) << "Ожидалась пустая вектор";
}

TEST_F(test_FileSearcher, Find_MaskWithAsterisk_ReturnsMatchingFiles)
{
    std::vector<std::string> inputs = { "../../../*.txt" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при поиске по маске *.txt";
    EXPECT_GE(result.value().size(), 1) << "Ожидался хотя бы один файл с расширением .txt";
}

TEST_F(test_FileSearcher, Find_MaskWithQuestionMark_ReturnsMatchingFiles)
{
    std::vector<std::string> inputs = { "../../../?MakeLists.txt" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при поиске по маске ?MakeLists.txt";
}

TEST_F(test_FileSearcher, Find_MaskWithAsteriskInPath_ReturnsMatchingFiles)
{
    std::vector<std::string> inputs = { "../../../**/*.cpp" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    // Тест может вернуть пустой результат, если не найдено .cpp файлов в подпапках
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при поиске по маске **/*.cpp";
}

TEST_F(test_FileSearcher, Find_MaskWithAsteriskInSrc_ReturnsMatchingFiles)
{
    std::vector<std::string> inputs = { "../../../src/**/*.cpp" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    // Тест может вернуть пустой результат, если не найдено .cpp файлов в src
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при поиске по маске src/**/*.cpp";
}

TEST_F(test_FileSearcher, Find_MixedExistingAndNonExistingFile_ReturnsError)
{
    std::vector<std::string> inputs = { "../../../CMakeLists.txt", "../../../nonexistent_file.txt" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_FALSE(result.has_value()) << "Ожидалась ошибка при наличии несуществующего файла";
    EXPECT_EQ(result.error(), 1) << "Ожидался код ошибки 1 для несуществующего файла";
}

TEST_F(test_FileSearcher, Find_AllowDuplicatesInMask_ReturnsNoError)
{
    // Дубликаты в масках могут быть допустимыми, если они приводят к разным путям
    std::vector<std::string> inputs = { "../../../*.md", "../../../README.md" };
    
    auto result = FileSearcher::Find(inputs.begin(), inputs.end());
    
    EXPECT_TRUE(result.has_value()) << "Ожидался успех при добавление одинаковых файлов с маской и без маски. Нет дублирования.";
}
#endif
} // namespace imgexc