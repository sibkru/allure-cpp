#include "GenericStep.h"

#include "StepType.h"


namespace allure { namespace model {

	GenericStep::GenericStep()
		:Step()
	{
	}

	GenericStep::GenericStep(const GenericStep& other)
		:Step(other)
	{
	}

	StepType GenericStep::getStepType() const
	{
		return StepType::GENERIC_STEP;
	}

	Step* GenericStep::clone() const
	{
		return new GenericStep(*this);
	}

}} // namespace allure::model
