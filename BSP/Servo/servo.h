#ifndef __SERVO_H
#define __SERVO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
 * @brief  初始化舵机 PWM（TIM4_CH3 / PB8）
 * @note   必须在 MX_TIM4_Init() 之后调用
 */
void Servo_Init(void);

/**
 * @brief  设置舵机角度
 * @param  angle  0 ~ 180（度）
 *                 0°   → 脉宽 0.5ms
 *                 90°  → 脉宽 1.5ms
 *                 180° → 脉宽 2.5ms
 */
void Servo_SetAngle(uint8_t angle);

/**
 * @brief  关锁：舵机转到 0°
 */
void Servo_Lock(void);

/**
 * @brief  开锁：舵机转到 180°
 */
void Servo_Unlock(void);

uint8_t Servo_GetStage();

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_H */
