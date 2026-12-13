#pragma once

#include "Step.h"


namespace allure { namespace model {

	class GenericStep : public Step
	{
	public:
		GenericStep();
		GenericStep(const GenericStep&);
		virtual ~GenericStep() = default;

		StepType getStepType() const override;
		Step* clone() const override;
	};

}} // namespace allure::model
