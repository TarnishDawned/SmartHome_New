#include "led_pwm.h"

#define LED_PWM_ARR   99   // 与 CubeMX 里 ARR 保持一致
#define LED_PWM_MAX   100

static uint8_t s_brightness = 0;

void LED_PWM_Init(void)
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    LED_SetBrightness(0);
}

void LED_SetBrightness(uint8_t percent)
{
    if (percent > LED_PWM_MAX)
    {
        percent = LED_PWM_MAX;
    }

    s_brightness = percent;

    // 占空比 = percent% * (ARR+1) / 100
    uint32_t ccr = (100 - percent) * (LED_PWM_ARR + 1) / 100;
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, ccr);
}

uint8_t LED_GetBrightness(void)
{
    return s_brightness;
}
