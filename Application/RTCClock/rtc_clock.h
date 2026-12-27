#ifndef RTC_CLOCK_H
#define RTC_CLOCK_H

#include <stdint.h>

#define NIGHT_START_HOUR      22   /* 22:00 起进入夜间模式 */
#define NIGHT_END_HOUR        7    /* 07:00 退出夜间模式 */

extern volatile uint8_t night_mode;

uint8_t RTCClock_GetMode();

#endif
