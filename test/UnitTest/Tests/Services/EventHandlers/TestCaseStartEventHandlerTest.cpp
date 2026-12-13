#include "stdafx.h"
#include "Services/EventHandlers/TestCaseStartEventHandler.h"

#include "Model/TestProgram.h"

#include "TestUtilities/Mocks/Services/System/MockTimeService.h"
#include "TestUtilities/Mocks/Services/System/MockUUIDGeneratorService.h"

#include <algorithm>
#include <functional>
#include <iomanip>
#include <sstream>

using namespace testing;
using namespace allure;
using namespace allure::test_utility;

namespace systelab { namespace gtest_allure { namespace unit_test {

	class TestCaseStartEventHandlerTest : public testing::Test
	{
		void SetUp()
		{
			setUpTestProgram();
			auto uuidGeneratorService = buildUUIDGeneratorService();
			auto timeService = buildTimeService();

			m_service = std::make_unique<service::TestCaseStartEventHandler>(m_testProgram, std::move(uuidGeneratorService), std::move(timeService));
		}

		void setUpTestProgram()
		{
			model::TestSuite finishedTestSuite;
			finishedTestSuite.setStage(model::Stage::FINISHED);
			m_testProgram.addTestSuite(finishedTestSuite);

			model::TestSuite runningTestSuite;
			runningTestSuite.setStage(model::Stage::RUNNING);
			runningTestSuite.setName("TestSuiteName");
			m_testProgram.addTestSuite(runningTestSuite);

			m_runningTestSuite = &m_testProgram.getTestSuite(1);
			m_testProgram.setRunningTestSuite(m_runningTestSuite);
		}

		std::unique_ptr<service::IUUIDGeneratorService> buildUUIDGeneratorService()
		{
			auto uuidGeneratorService = std::make_unique<MockUUIDGeneratorService>();
			m_uuidGeneratorService = uuidGeneratorService.get();

			m_generatedUUID = "test-uuid-1234";
			ON_CALL(*m_uuidGeneratorService, generateUUID()).WillByDefault(Return(m_generatedUUID));

			return uuidGeneratorService;
		}

		std::unique_ptr<service::ITimeService> buildTimeService()
		{
			auto timeService = std::make_unique<MockTimeService>();
			m_timeService = timeService.get();

			m_currentTime = 987654321;
			ON_CALL(*m_timeService, getCurrentTime()).WillByDefault(Return(m_currentTime));

			return timeService;
		}

	protected:
		std::unique_ptr<service::TestCaseStartEventHandler> m_service;
		model::TestProgram m_testProgram;
		MockUUIDGeneratorService* m_uuidGeneratorService;
		MockTimeService* m_timeService;

		model::TestSuite* m_runningTestSuite;
		std::string m_generatedUUID;
		std::int64_t m_currentTime;
	};

	std::string generateStableId(const std::string& fullName)
	{
		std::hash<std::string> hasher;
		size_t hashValue = hasher(fullName);
		std::stringstream ss;
		ss << std::hex << std::setfill('0') << std::setw(16) << hashValue;
		return ss.str();
	}


	TEST_F(TestCaseStartEventHandlerTest, testHandleTestCaseStartAddsStartedTestCaseIntoRunningSuite)
	{
		std::string startedTestCaseName = "StartedTestCase";
		m_service->handleTestCaseStart(startedTestCaseName);

		ASSERT_EQ(1, m_runningTestSuite->getTestCases().size());

		model::TestCase& addedTestCase = m_runningTestSuite->getTestCases()[0];
		const std::string expectedFullName = "TestSuiteName.StartedTestCase";
		const std::string expectedStableId = generateStableId(expectedFullName);
		EXPECT_EQ(m_generatedUUID, addedTestCase.getUUID());
		EXPECT_EQ(startedTestCaseName, addedTestCase.getName());
		EXPECT_EQ(expectedFullName, addedTestCase.getFullName());
		EXPECT_EQ(expectedStableId, addedTestCase.getHistoryId());
		EXPECT_EQ(expectedStableId, addedTestCase.getTestCaseId());

		// Synthetic hash should not be emitted as an ALLURE_ID label (reserved for explicit TMS/TestOps IDs)
		auto allureIdLabel = std::find_if(addedTestCase.getLabels().begin(), addedTestCase.getLabels().end(),
				[](const allure::model::Label& label) { return label.getName() == "ALLURE_ID"; });
		EXPECT_EQ(allureIdLabel, addedTestCase.getLabels().end());
		EXPECT_EQ(m_currentTime, addedTestCase.getStart());
		EXPECT_EQ(model::Stage::RUNNING, addedTestCase.getStage());
		EXPECT_EQ(model::Status::UNKNOWN, addedTestCase.getStatus());
	}

	TEST_F(TestCaseStartEventHandlerTest, testHandleTestCaseStartInheritsSuiteLabelsAndDeduplicatesSingletons)
	{
		model::Label epicLabel;
		epicLabel.setName("epic");
		epicLabel.setValue("CoreEpic");
		m_runningTestSuite->addLabel(epicLabel);

		model::Label layerLabel;
		layerLabel.setName("layer");
		layerLabel.setValue("module");
		m_runningTestSuite->addLabel(layerLabel);

		model::Label severityLabel;
		severityLabel.setName("severity");
		severityLabel.setValue("critical");
		m_runningTestSuite->addLabel(severityLabel);

		m_service->handleTestCaseStart("InheritedTestCase");
		model::TestCase& addedTestCase = m_runningTestSuite->getTestCases()[0];

		model::Label langOverride;
		langOverride.setName("language");
		langOverride.setValue("lua");
		addedTestCase.addLabel(langOverride);

		model::Label asId1;
		asId1.setName("AS_ID");
		asId1.setValue("100");
		addedTestCase.addLabel(asId1);
		model::Label asId2;
		asId2.setName("AS_ID");
		asId2.setValue("200");
		addedTestCase.addLabel(asId2);

		model::Label tag1;
		tag1.setName("tag");
		tag1.setValue("cpp");
		addedTestCase.addLabel(tag1);
		model::Label tag2;
		tag2.setName("tag");
		tag2.setValue("lua");
		addedTestCase.addLabel(tag2);
		addedTestCase.addLabel(tag2);

		auto countByName = [&](const std::string& name) {
			return std::count_if(addedTestCase.getLabels().begin(), addedTestCase.getLabels().end(),
				[&](const allure::model::Label& l) { return l.getName() == name; });
		};
		auto findValue = [&](const std::string& name) -> std::string {
			auto it = std::find_if(addedTestCase.getLabels().begin(), addedTestCase.getLabels().end(),
				[&](const allure::model::Label& l) { return l.getName() == name; });
			return it != addedTestCase.getLabels().end() ? it->getValue() : "";
		};

		EXPECT_EQ(1, countByName("epic"));
		EXPECT_EQ("CoreEpic", findValue("epic"));
		EXPECT_EQ(1, countByName("layer"));
		EXPECT_EQ("module", findValue("layer"));
		EXPECT_EQ(1, countByName("severity"));
		EXPECT_EQ("critical", findValue("severity"));
		EXPECT_EQ(1, countByName("language"));
		EXPECT_EQ("lua", findValue("language"));
		EXPECT_EQ(1, countByName("AS_ID"));
		EXPECT_EQ("200", findValue("AS_ID"));
		EXPECT_EQ(2, countByName("tag"));
	}

	TEST_F(TestCaseStartEventHandlerTest, testHandleTestCaseStartDerivesFrameworkLabelFromTestProgram)
	{
		m_testProgram.setFrameworkName("CppUTest");
		m_service->handleTestCaseStart("CppUTestCase");

		const model::TestCase& addedTestCase = m_runningTestSuite->getTestCases()[0];
		auto it = std::find_if(addedTestCase.getLabels().begin(), addedTestCase.getLabels().end(),
			[](const allure::model::Label& l) { return l.getName() == "framework"; });
		ASSERT_NE(it, addedTestCase.getLabels().end());
		EXPECT_EQ("cpputest", it->getValue());
	}

	TEST_F(TestCaseStartEventHandlerTest, testSuiteSupportsMultipleTagLabelsAndOverwritesSingletons)
	{
		model::Label tag1;
		tag1.setName("tag");
		tag1.setValue("smoke");
		m_runningTestSuite->addLabel(tag1);

		model::Label tag2;
		tag2.setName("tag");
		tag2.setValue("regression");
		m_runningTestSuite->addLabel(tag2);

		m_runningTestSuite->addLabel(tag1);

		model::Label sev1;
		sev1.setName("severity");
		sev1.setValue("normal");
		m_runningTestSuite->addLabel(sev1);

		model::Label sev2;
		sev2.setName("severity");
		sev2.setValue("critical");
		m_runningTestSuite->addLabel(sev2);

		m_service->handleTestCaseStart("SuiteTagInheritance");
		const model::TestCase& addedTestCase = m_runningTestSuite->getTestCases()[0];

		const auto& labels = addedTestCase.getLabels();
		EXPECT_EQ(2, std::count_if(labels.begin(), labels.end(),
			[](const allure::model::Label& l) { return l.getName() == "tag"; }));
		EXPECT_EQ(1, std::count_if(labels.begin(), labels.end(),
			[](const allure::model::Label& l) { return l.getName() == "severity"; }));
		auto sevIt = std::find_if(labels.begin(), labels.end(),
			[](const allure::model::Label& l) { return l.getName() == "severity"; });
		ASSERT_NE(sevIt, labels.end());
		EXPECT_EQ("critical", sevIt->getValue());
	}

	TEST_F(TestCaseStartEventHandlerTest, testHandleTestCaseStartThrowsExceptionWhenNoRunningTestSuite)
	{
		m_testProgram.clearTestSuites();
		m_testProgram.setRunningTestSuite(nullptr);
		ASSERT_THROW(m_service->handleTestCaseStart("StartedTestCase"),
					 service::TestCaseStartEventHandler::NoRunningTestSuiteException);
	}

}}}
