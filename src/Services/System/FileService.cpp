#include "FileService.h"

#include <filesystem>
#include <fstream>


namespace allure { namespace service {

	FileService::FileService()
	{
	}

	void FileService::saveFile(const std::string& filePath, const std::string& fileContent) const
	{
		createFileFolder(filePath);

		try
		{
			std::ofstream outputFileStream;
			outputFileStream.exceptions(~std::ofstream::goodbit);
			outputFileStream.open(filePath, std::ios::binary);

			outputFileStream.write(fileContent.data(), static_cast<std::streamsize>(fileContent.size()));
			outputFileStream.close();
		}
		catch (std::ofstream::failure& exc)
		{
			throw UnableToWriteFileException(filePath, exc.what());
		}
	}

	void FileService::createFileFolder(const std::string& filepath) const
	{
		const std::filesystem::path parent = std::filesystem::path(filepath).parent_path();
		if (parent.empty())
		{
			return;
		}

		std::error_code ec;
		std::filesystem::create_directories(parent, ec);
		if (ec)
		{
			throw UnableToWriteFileException(parent.string(), ec.message());
		}
	}

}} // namespace allure::service
