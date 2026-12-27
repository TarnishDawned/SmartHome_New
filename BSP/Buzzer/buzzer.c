/* buzzer.c */
#include "buzzer.h"

/* 低电平触发的有源蜂鸣器：低电平响，高电平停 */

volatile uint8_t alarm_stage = 0;

void Buzzer_Init(void)
{
    Buzzer_Off();     // 确保上电不响
}

void Buzzer_On(void)
{
    HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);  // 低 → 响
    alarm_stage = 1;
}

void Buzzer_Off(void)
{
    HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);    // 高 → 停
    alarm_stage = 0;
}

void Buzzer_Beep(uint16_t ms)
{
    Buzzer_On();
    HAL_Delay(ms);
    Buzzer_Off();
}

void Buzzer_Beeps(uint8_t times, uint16_t on_ms, uint16_t off_ms)
{
    for (uint8_t i = 0; i < times; i++)
    {
        Buzzer_On();
        HAL_Delay(on_ms);
        Buzzer_Off();
        if (i < times - 1)
            HAL_Delay(off_ms);
    }
}

uint8_t Buzzer_GetStage(void)
{
	return alarm_stage;
}
