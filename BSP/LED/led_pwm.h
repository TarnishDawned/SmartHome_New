#ifndef __LED_PWM_H
#define __LED_PWM_H

#include "main.h"
#include "tim.h"
#include <stdint.h>

void LED_PWM_Init(void);
void LED_SetBrightness(uint8_t percent);   // 0~100
uint8_t LED_GetBrightness(void);

#endif
