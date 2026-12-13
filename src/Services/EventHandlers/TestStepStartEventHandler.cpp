#include "TestStepStartEventHandler.h"

#include "Model/Action.h"
#include "Model/ExpectedResult.h"
#include "Model/GenericStep.h"
#include "Model/StepType.h"
#include "Model/TestProgram.h"
#include "Services/System/ITimeService.h"


namespace allure { namespace service {

	TestStepStartEventHandler::TestStepStartEventHandler(model::TestProgram& testProgram,
														 std::unique_ptr<ITimeService> timeService)
		:m_testProgram(testProgram)
		,m_timeService(std::move(timeService))
	{
	}

	void TestStepStartEventHandler::handleTestStepStart(const std::string& testStepName, bool isAction) const
	{
		const auto stepType = isAction ? model::StepType::ACTION_STEP : model::StepType::EXPECTED_RESULT_STEP;
		handleTestStepStart(testStepName, stepType);
	}

	void TestStepStartEventHandler::handleTestStepStart(const std::string& testStepName, model::StepType stepType) const
	{
		auto step = buildStep(stepType);
		step->setName(testStepName);
		step->setStart(m_timeService->getCurrentTime());
		step->setStage(model::Stage::RUNNING);
		step->setStatus(model::Status::UNKNOWN);

		auto& testCase = getRunningTestCase();

		// Check if there's a running step to nest within
		model::Step* runningStep = testCase.getRunningStep();
		if (runningStep != nullptr)
		{
			// Add as nested step to the currently running step
			runningStep->addStep(std::move(step));
		}
		else
		{
			// No running step, add as top-level step to test case
			testCase.addStep(std::move(step));
		}
	}

	std::unique_ptr<model::Step> TestStepStartEventHandler::buildStep(model::StepType stepType) const
	{
		if (stepType == model::StepType::ACTION_STEP)
		{
			return std::make_unique<model::Action>();
		}
		if (stepType == model::StepType::EXPECTED_RESULT_STEP)
		{
			return std::make_unique<model::ExpectedResult>();
		}
		return std::make_unique<model::GenericStep>();
	}

	model::TestCase& TestStepStartEventHandler::getRunningTestCase() const
	{
		model::TestCase* testCase = m_testProgram.getRunningTestCase();
		if (!testCase)
		{
			throw NoRunningTestCaseException();
		}
		return *testCase;
	}

	model::TestSuite& TestStepStartEventHandler::getRunningTestSuite() const
	{
		model::TestSuite* testSuite = m_testProgram.getRunningTestSuite();
		if (!testSuite)
		{
			throw NoRunningTestSuiteException();
		}
		return *testSuite;
	}

}} // namespace allure::service
