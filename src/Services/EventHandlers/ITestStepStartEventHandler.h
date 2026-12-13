#pragma once

#include "Model/StepType.h"

#include <string>


namespace allure { namespace service {

	class ITestStepStartEventHandler
	{
	public:
		virtual ~ITestStepStartEventHandler() = default;

		virtual void handleTestStepStart(const std::string& testStepDescription, bool isAction) const = 0;

		virtual void handleTestStepStart(const std::string& testStepDescription, model::StepType stepType) const
		{
			handleTestStepStart(testStepDescription, stepType == model::StepType::ACTION_STEP);
		}
	};

}} // namespace allure::service
