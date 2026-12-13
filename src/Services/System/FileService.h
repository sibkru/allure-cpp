#pragma once

#include "IFileService.h"

namespace allure { namespace service {

	class FileService : public IFileService
	{
	public:
		FileService();
		virtual ~FileService() = default;

		void saveFile(const std::string& filePath, const std::string& fileContent) const;

	private:
		void createFileFolder(const std::string& filePath) const;
	};

}} // namespace allure::service
