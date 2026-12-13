#include "stdafx.h"
#include "Services/System/TimeService.h"

#include <chrono>
#include <thread>


using namespace allure;

namespace systelab { namespace gtest_allure { namespace unit_test {

	class TimeServiceTest : public testing::Test
	{
	protected:
		service::TimeService m_service;
	};


	TEST_F(TimeServiceTest, testGetCurrentTimeReturnsGreaterOrEqualTimeOnSecondCall)
	{
		std::int64_t currentTime1 = m_service.getCurrentTime();
		std::int64_t currentTime2 = m_service.getCurrentTime();
		ASSERT_GE(currentTime2, currentTime1);
	}

	TEST_F(TimeServiceTest, testGetCurrentTimeReturnsTime2SecondsGreaterAfterWaiting2Seconds)
	{
		std::int64_t currentTime1 = m_service.getCurrentTime();
		std::this_thread::sleep_for(std::chrono::seconds(2));
		std::int64_t currentTime2 = m_service.getCurrentTime();

		ASSERT_GE(currentTime2, currentTime1+2);
	}

	TEST_F(TimeServiceTest, testGetCurrentTimeReturns64BitMillisecondsSinceEpoch)
	{
		std::int64_t currentTime = m_service.getCurrentTime();
		ASSERT_GT(currentTime, 1700000000000LL);
	}

}}}
