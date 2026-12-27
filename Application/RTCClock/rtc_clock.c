#include "kkrtc/kk_rtc.h"
#include "RTCClock/rtc_clock.h"

volatile uint8_t night_mode = 0;

uint8_t RTCClock_GetMode()
{
	struct tm *now = KK_RTC_GetTime();  /* 获取当前时间结构体指针 */

	if (now->tm_hour >= NIGHT_START_HOUR || now->tm_hour < NIGHT_END_HOUR)
	{
		night_mode = 1;
		return night_mode;
	}
	else
	{
		night_mode = 0;
		return night_mode;
	}
}

