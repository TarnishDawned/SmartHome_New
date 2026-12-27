#include "auto_lighting.h"
#include "LED/led_pwm.h"
#include "LightSensor/light_sensor.h"
#include "ModeSwitch/mode_switch.h"
#include "RTCClock/rtc_clock.h"
#include "Buzzer/buzzer.h"

static uint8_t brightness;

void AutoLighting_Control()
{
	LightSensor_Update();
    if (control_mode == MODE_AUTO)
     {
         /* 自动模式下：夜间强制关闭；光照充足关闭；越暗越亮 */
         if (RTCClock_GetMode())
         {
             brightness = 0;
         }
         else if (LightSensor_GetPercent() >= LIGHT_AUTO_ON_PERCENT)
         {
             brightness = 0;
         }
         else
         {
             brightness = (uint8_t)((LIGHT_AUTO_ON_PERCENT - LightSensor_GetPercent()) * 100.0f / LIGHT_AUTO_ON_PERCENT + 0.5f);
         }
         LED_SetBrightness(brightness);
     }

     /* --- 2. 蜂鸣器逻辑 --- */
     if (control_mode == MODE_AUTO)
     {
         /* 自动模式下：光照低于阈值且非夜间，自动报警 */
         if (LightSensor_GetPercent() < LIGHT_ALARM_PERCENT && !night_mode)
         {
             Buzzer_On();
         }
         else
         {
             Buzzer_Off();
         }
     }
}

