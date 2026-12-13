#include "TestCaseStartEventHandler.h"

#include "Model/TestProgram.h"
#include "Model/Label.h"
#include "Services/System/ITimeService.h"
#include "Services/System/IUUIDGeneratorService.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <thread>

#ifdef _WIN32
	#include <winsock2.h>
	#pragma comment(lib, "ws2_32.lib")
#else
	#include <unistd.h>
#endif


namespace allure { namespace service {

	namespace {
		// Simple hash function for generating stable ids (deterministic within same binary)
		std::string generateSimpleHash(const std::string& input)
		{
			std::hash<std::string> hasher;
			size_t hashValue = hasher(input);
			std::stringstream ss;
			ss << std::hex << std::setfill('0') << std::setw(16) << hashValue;
			return ss.str();
		}

		std::string getHostname()
		{
			char hostname[256];
			#ifdef _WIN32
				WSADATA wsaData;
				WSAStartup(MAKEWORD(2, 2), &wsaData);
				if (gethostname(hostname, sizeof(hostname)) == 0)
				{
					WSACleanup();
					return std::string(hostname);
				}
				WSACleanup();
			#else
				if (gethostname(hostname, sizeof(hostname)) == 0)
				{
					return std::string(hostname);
				}
			#endif
			return "localhost";
		}

		std::string normalizeFrameworkLabel(const std::string& frameworkName)
		{
			if (frameworkName.empty())
			{
				return "googletest";
			}
			std::string lowered = frameworkName;
			std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char ch) {
				return static_cast<char>(std::tolower(ch));
			});
			return lowered;
		}

		std::string getThreadId()
		{
			std::stringstream ss;
			ss << std::this_thread::get_id();
			return ss.str();
		}
	}

	TestCaseStartEventHandler::TestCaseStartEventHandler(model::TestProgram& testProgram,
														 std::unique_ptr<IUUIDGeneratorService> uuidGeneratorService,
														 std::unique_ptr<ITimeService> timeService)
		:m_testProgram(testProgram)
		,m_uuidGeneratorService(std::move(uuidGeneratorService))
		,m_timeService(std::move(timeService))
	{
	}

	void TestCaseStartEventHandler::handleTestCaseStart(const std::string& testCaseName) const
	{
		auto& testSuite = getRunningTestSuite();

		model::TestCase testCase;
		std::string uuid = m_uuidGeneratorService->generateUUID();

		testCase.setUUID(uuid);
		testCase.setName(testCaseName);

		// Set fullName (for GoogleTest, this is TestSuiteName.TestCaseName)
		std::string fullName = testSuite.getName() + "." + testCaseName;
		testCase.setFullName(fullName);

		// Stable ID used for Allure 2 (historyId) and Allure 3 / TestOps (testCaseId)
		const std::string stableId = generateSimpleHash(fullName);
		testCase.setTestCaseId(stableId);
		testCase.setHistoryId(stableId);

		testCase.setStart(m_timeService->getCurrentTime());
		testCase.setStage(model::Stage::RUNNING);
		testCase.setStatus(model::Status::UNKNOWN);

		// Add common labels and inherit suite-level labels
		addCommonLabels(testCase, testSuite.getName());
		inheritSuiteLabels(testCase, testSuite);

		testSuite.addTestCase(testCase);

		// Update cache pointer to the newly added test case
		auto& testCases = testSuite.getTestCases();
		m_testProgram.setRunningTestCase(&testCases[testCases.size() - 1]);
	}

	void TestCaseStartEventHandler::handleTestCaseStart(const ITestMetadata& metadata) const
	{
		auto& testSuite = getRunningTestSuite();

		model::TestCase testCase;
		std::string uuid = m_uuidGeneratorService->generateUUID();

		testCase.setUUID(uuid);
		testCase.setName(metadata.getTestName());
		testCase.setFullName(metadata.getFullName());

		const std::string stableId = generateSimpleHash(metadata.getFullName());
		testCase.setTestCaseId(stableId);
		testCase.setHistoryId(stableId);

		testCase.setStart(m_timeService->getCurrentTime());
		testCase.setStage(model::Stage::RUNNING);
		testCase.setStatus(model::Status::UNKNOWN);

		// Add parameters if this is a parametric test
		if (metadata.hasTypeParameter())
		{
			model::Parameter typeParam;
			typeParam.setName("type");
			typeParam.setValue(metadata.getTypeParameter());
			testCase.addParameter(typeParam);
		}

		if (metadata.hasValueParameter())
		{
			model::Parameter valueParam;
			valueParam.setName("value");
			valueParam.setValue(metadata.getValueParameter());
			testCase.addParameter(valueParam);
		}

		// Add common labels and inherit suite-level labels
		addCommonLabels(testCase, metadata.getSuiteName());
		inheritSuiteLabels(testCase, testSuite);

		testSuite.addTestCase(testCase);

		// Update cache pointer to the newly added test case
		auto& testCases = testSuite.getTestCases();
		m_testProgram.setRunningTestCase(&testCases[testCases.size() - 1]);
	}

	void TestCaseStartEventHandler::addCommonLabels(model::TestCase& testCase, const std::string& suiteName) const
	{
		// Add critical labels for Allure 2 compatibility
		model::Label suiteLabel;
		suiteLabel.setName("suite");
		suiteLabel.setValue(suiteName);
		testCase.addLabel(suiteLabel);

		model::Label packageLabel;
		packageLabel.setName("package");
		packageLabel.setValue(suiteName);
		testCase.addLabel(packageLabel);

		model::Label frameworkLabel;
		frameworkLabel.setName("framework");
		frameworkLabel.setValue(normalizeFrameworkLabel(m_testProgram.getFrameworkName()));
		testCase.addLabel(frameworkLabel);

		model::Label languageLabel;
		languageLabel.setName("language");
		languageLabel.setValue("cpp");
		testCase.addLabel(languageLabel);

		model::Label severityLabel;
		severityLabel.setName("severity");
		severityLabel.setValue("normal");
		testCase.addLabel(severityLabel);

		// Add host and thread labels for Timeline view
		model::Label hostLabel;
		hostLabel.setName("host");
		hostLabel.setValue(getHostname());
		testCase.addLabel(hostLabel);

		model::Label threadLabel;
		threadLabel.setName("thread");
		threadLabel.setValue(getThreadId());
		testCase.addLabel(threadLabel);
	}

	void TestCaseStartEventHandler::inheritSuiteLabels(model::TestCase& testCase, const model::TestSuite& testSuite) const
	{
		for (const auto& label : testSuite.getLabels())
		{
			const std::string& name = label.getName();
			if (name == "suite" || name == "NAME" || name == "TMS_ID" || name == "DESCRIPTION")
			{
				continue;
			}
			testCase.addLabel(label);
		}
	}

	model::TestSuite& TestCaseStartEventHandler::getRunningTestSuite() const
	{
		model::TestSuite* testSuite = m_testProgram.getRunningTestSuite();
		if (!testSuite)
		{
			throw NoRunningTestSuiteException();
		}
		return *testSuite;
	}

}} // namespace allure::service
