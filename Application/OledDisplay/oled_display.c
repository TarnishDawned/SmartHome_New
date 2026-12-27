#include <stdio.h>

#include "OLED/oled.h"
#include "OLED/font.h"
#include "AHT20/aht20.h"
#include "LED/led_pwm.h"
#include "LightSensor/light_sensor.h"
#include "Buzzer/buzzer.h"
#include "kkrtc/kk_rtc.h"
#include "ModeSwitch/mode_switch.h"
#include "Servo/servo.h"
#include "LockCommandHandle/lock_command_handle.h"
#include "oled_display.h"

#define OLED_REFRESH_MS 200

enum Display_Page display_page = PAGE_TEMP_HUMI;
char oled_buf[50];

void OledDisplay_PageDisplay()
{
	enum Display_Page page_to_show = display_page;
	if (lock_display_until != 0 && (int32_t)(lock_display_until - HAL_GetTick()) > 0)
	{
	    page_to_show = PAGE_LOCK;
	}
	else
	{
	    lock_display_until = 0;
	}

	switch (page_to_show)
	{
		case PAGE_TEMP_HUMI:
		{
			AHT20_Measure();
			float temperature = AHT20_Temperature();
			float humidity = AHT20_Humidity();

			OLED_NewFrame();
			if (temperature > -40.0f && temperature < 80.0f && humidity >= 0.0f && humidity <= 100.0f)
			{
			  sprintf(oled_buf, "T: %.2f", temperature);
			  OLED_PrintString(0, 0, oled_buf, &font16x16, OLED_COLOR_NORMAL);
			  sprintf(oled_buf, "H: %.2f%%", humidity);
			  OLED_PrintString(0, 16, oled_buf, &font16x16, OLED_COLOR_NORMAL);
			}
			else
			{
			  OLED_PrintString(0, 0, "T: ERR", &font16x16, OLED_COLOR_NORMAL);
			  OLED_PrintString(0, 16, "H: ERR", &font16x16, OLED_COLOR_NORMAL);
			}
			OLED_ShowFrame();
			HAL_Delay(OLED_REFRESH_MS);
			break;
		}

		case PAGE_LIGHT:
		{
            OLED_NewFrame();
            sprintf(oled_buf, "Light:%3d%%", (int)(LightSensor_GetPercent() + 0.5f));
            OLED_PrintString(0, 0, oled_buf, &font16x16, OLED_COLOR_NORMAL);
            sprintf(oled_buf, "LED  :%3d%%", LED_GetBrightness());
            OLED_PrintString(0, 16, oled_buf, &font16x16, OLED_COLOR_NORMAL);

            if (Buzzer_GetStage())
            {
                OLED_PrintString(0, 48, "!! ALARM !!", &font16x16, OLED_COLOR_NORMAL);
            }

            OLED_ShowFrame();
            HAL_Delay(OLED_REFRESH_MS);
            break;
		}

		case PAGE_CLOCK:
		{
            struct tm *t = KK_RTC_GetTime();  /* 获取时间 */

            OLED_NewFrame();
            // tm_hour, tm_min, tm_sec 直接就是时分秒
            sprintf(oled_buf, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
            OLED_PrintString(0, 0, oled_buf, &font16x16, OLED_COLOR_NORMAL);

            // tm_year 是 1900 年起的偏移，所以要 +1900；tm_mon 是 0-11，所以要 +1
            sprintf(oled_buf, "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
            OLED_PrintString(0, 16, oled_buf, &font16x16, OLED_COLOR_NORMAL);

            OLED_ShowFrame();
            HAL_Delay(OLED_REFRESH_MS);
            break;
		}

		case PAGE_MODE:
		{
            OLED_NewFrame();
            OLED_PrintString(0, 0, "MODE:", &font16x16, OLED_COLOR_NORMAL);

            if (control_mode == MODE_AUTO)
            {
                OLED_PrintString(0, 16, "AUTO", &font16x16, OLED_COLOR_NORMAL);
            }
            else
            {
                OLED_PrintString(0, 16, "MANUAL", &font16x16, OLED_COLOR_NORMAL);
            }

            OLED_ShowFrame();
            HAL_Delay(OLED_REFRESH_MS);
            break;
		}

		case PAGE_LOCK:
		{
            OLED_NewFrame();
            OLED_PrintString(0, 0, "Smart Lock", &font16x16, OLED_COLOR_NORMAL);
            sprintf(oled_buf, "LOCK: %s", Servo_GetStage() ? "OPEN" : "CLOSE");
            OLED_PrintString(0, 16, oled_buf, &font16x16, OLED_COLOR_NORMAL);
            OLED_PrintString(0, 32, "Please wait...", &font16x16, OLED_COLOR_NORMAL);
            OLED_ShowFrame();
            HAL_Delay(100);
            break;
		}

		default:
		{
			display_page = PAGE_TEMP_HUMI;
			break;
		}
	}
}
