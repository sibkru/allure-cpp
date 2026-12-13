#include "stdafx.h"
#include "Services/System/FileService.h"

#include <filesystem>
#include <fstream>


using namespace allure;

namespace systelab { namespace gtest_allure { namespace unit_test {

	class FileServiceTest : public testing::Test
	{
		void SetUp()
		{
			m_testFilepath = "FileServiceTest.txt";
			remove(m_testFilepath.c_str());
		}

		void TearDown()
		{
			remove(m_testFilepath.c_str());
		}

	protected:
		std::unique_ptr<std::string> readBinaryFile(const std::string& filepath)
		{
			std::ifstream fileStream(filepath, std::ios::binary);
			if (!fileStream.good())
			{
				return std::unique_ptr<std::string>();
			}

			std::stringstream buffer;
			buffer << fileStream.rdbuf();
			return std::make_unique<std::string>(buffer.str());
		}

		std::unique_ptr<std::string> readFile(std::string& filepath)
		{
			std::ifstream fileStream(filepath);
			if (!fileStream.good())
			{
				return std::unique_ptr<std::string>();
			}

			std::stringstream buffer;
			buffer << fileStream.rdbuf();
			std::string content = buffer.str();

			return std::unique_ptr<std::string>(new std::string(content));
		}

	protected:
		service::FileService m_service;
		std::string m_testFilepath;
	};


	TEST_F(FileServiceTest, testSaveFileWritesGivenContentIntoGivenFilepath)
	{
		std::string expectedFileContent = "This is the test content to write";
		m_service.saveFile(m_testFilepath, expectedFileContent);

		std::unique_ptr<std::string> fileContent = readFile(m_testFilepath);
		ASSERT_TRUE(fileContent != NULL);
		ASSERT_EQ(expectedFileContent, *fileContent);
	}

	TEST_F(FileServiceTest, testSaveFileCreatesNestedAbsoluteDirectories)
	{
		const std::filesystem::path baseDir = std::filesystem::temp_directory_path() / "allure_cpp_fileservice_test";
		std::error_code ec;
		std::filesystem::remove_all(baseDir, ec);

		const std::filesystem::path targetPath = baseDir / "nested" / "result.json";
		std::string pathStr = targetPath.string();
		const std::string expectedContent = "{\"status\":\"passed\"}";

		m_service.saveFile(pathStr, expectedContent);

		std::unique_ptr<std::string> fileContent = readFile(pathStr);
		ASSERT_TRUE(fileContent != NULL);
		ASSERT_EQ(expectedContent, *fileContent);

		std::filesystem::remove_all(baseDir, ec);
	}

	TEST_F(FileServiceTest, testSaveFilePreservesBinaryBytesWithoutNewlineTranslation)
	{
		const std::string binaryContent = std::string("PNG\0\n\r\nDATA\0END", 15);
		m_service.saveFile(m_testFilepath, binaryContent);

		std::unique_ptr<std::string> actual = readBinaryFile(m_testFilepath);
		ASSERT_TRUE(actual != NULL);
		ASSERT_EQ(binaryContent, *actual);
	}

#if defined(_WIN32)
	TEST_F(FileServiceTest, testSaveFileThrowsExceptionWhenUnableToWriteIntoFile)
	{
		std::string invalidFileName = "<|?s>";
		ASSERT_THROW(m_service.saveFile(invalidFileName, "TestContent"), service::IFileService::UnableToWriteFileException);
	}
#endif

}}}
