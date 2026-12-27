/* buzzer.h */
#ifndef __BUZZER_H
#define __BUZZER_H

#include "main.h"

extern volatile uint8_t alarm_stage;

void Buzzer_Init(void);
void Buzzer_On(void);
void Buzzer_Off(void);
void Buzzer_Beep(uint16_t ms);              // 响 ms 毫秒
void Buzzer_Beeps(uint8_t times, uint16_t on_ms, uint16_t off_ms);  // 响 times 次
uint8_t Buzzer_GetStage();	// 获取当前蜂鸣器状态

#endif
