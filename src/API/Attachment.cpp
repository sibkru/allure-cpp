#include "Attachment.h"
#include "Core.h"
#include "../Model/Attachment.h"
#include "../Model/Step.h"
#include "../Services/System/IFileService.h"
#include "../Services/System/IUUIDGeneratorService.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace allure {

namespace {

std::string toLowerAscii(std::string_view input) {
    std::string out(input);
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return out;
}

std::string mimeTypeForExtension(std::string_view ext) {
    const std::string lower = toLowerAscii(ext);
    if (lower == ".txt" || lower == ".log") return "text/plain";
    if (lower == ".html" || lower == ".htm") return "text/html";
    if (lower == ".csv") return "text/csv";
    if (lower == ".svg") return "image/svg+xml";
    if (lower == ".png") return "image/png";
    if (lower == ".jpg" || lower == ".jpeg") return "image/jpeg";
    if (lower == ".json") return "application/json";
    if (lower == ".xml") return "application/xml";
    if (lower == ".pdf") return "application/pdf";
    return "application/octet-stream";
}

std::string extensionForMimeType(std::string_view mimeType) {
    const std::string lower = toLowerAscii(mimeType);
    if (lower.find("text/html") == 0) return ".html";
    if (lower.find("text/csv") == 0) return ".csv";
    if (lower.find("text/xml") == 0) return ".xml";
    if (lower.find("image/svg+xml") == 0) return ".svg";
    if (lower.find("image/png") == 0) return ".png";
    if (lower.find("image/jpeg") == 0) return ".jpg";
    if (lower.find("application/json") == 0) return ".json";
    if (lower.find("application/xml") == 0) return ".xml";
    if (lower.find("application/pdf") == 0) return ".pdf";
    if (lower.find("text/") == 0) return ".txt";
    return ".dat";
}

} // namespace

Attachment Attachment::fromBinary(std::string_view name, std::string_view mimeType,
                                  const void* data, size_t size) {
    Attachment att;
    att.m_name = name;
    att.m_type = mimeType;

    if (data && size > 0) {
        att.m_data.resize(size);
        std::memcpy(att.m_data.data(), data, size);
    }

    return att;
}

Attachment Attachment::fromText(std::string_view name, std::string_view content) {
    return fromBinary(name, "text/plain", content.data(), content.size());
}

Attachment Attachment::fromJson(std::string_view name, std::string_view content) {
    return fromBinary(name, "application/json", content.data(), content.size());
}

Attachment Attachment::fromFile(std::string_view name, std::string_view filePath) {
    Attachment att;
    att.m_name = name;

    std::ifstream file(std::string(filePath), std::ios::binary | std::ios::ate);
    if (file.is_open()) {
        const std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        if (size > 0) {
            att.m_data.resize(static_cast<size_t>(size));
            if (file.read(att.m_data.data(), size)) {
                att.m_type = mimeTypeForExtension(std::filesystem::path(filePath).extension().string());
            } else {
                att.m_data.clear();
            }
        }
    }

    return att;
}

void Attachment::attach() {
    auto* testCase = detail::getTestProgram().getRunningTestCase();
    if (!testCase || m_data.empty()) {
        return;
    }

    auto factory = detail::getServicesFactory();
    auto uuidGenerator = factory->buildUUIDGeneratorService();
    auto fileService = factory->buildFileService();

    const std::string filename = uuidGenerator->generateUUID() + "-attachment" + extensionForMimeType(m_type);
    const std::filesystem::path outputFolder(detail::getTestProgram().getOutputFolder());
    const std::string filepath = (outputFolder / filename).string();

    try {
        fileService->saveFile(filepath, std::string(m_data.data(), m_data.size()));
    } catch (const service::IFileService::UnableToWriteFileException&) {
        return;
    }

    // Add attachment reference to deepest running step, or test case if outside steps
    model::Attachment attachment;
    attachment.setName(m_name);
    attachment.setSource(filename);
    attachment.setType(m_type);
    if (auto* runningStep = testCase->getRunningStep()) {
        runningStep->addAttachment(attachment);
    } else {
        testCase->addAttachment(attachment);
    }
}

void attachText(std::string_view name, std::string_view content) {
    Attachment::fromText(name, content).attach();
}

void attachJson(std::string_view name, std::string_view content) {
    Attachment::fromJson(name, content).attach();
}

void attachFile(std::string_view name, std::string_view filePath) {
    Attachment::fromFile(name, filePath).attach();
}

} // namespace allure
