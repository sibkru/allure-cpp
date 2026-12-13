#pragma once

#include <cstdint>
#include <string>


namespace allure { namespace service {

	class ITimeService
	{
	public:
		virtual ~ITimeService() = default;

		virtual std::int64_t getCurrentTime() const = 0;
	};

}} // namespace allure::service
