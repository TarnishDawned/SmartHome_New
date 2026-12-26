#include "servo.h"
#include "tim.h"

/*
 * ============================================================
 *  舵机驱动  —  TIM4_CH4 / PB9  —  50Hz 硬件 PWM
 * ============================================================
 *
 *  时基计算：
 *    TIM4 时钟       = 72MHz（APB1 分频 2，定时器倍频回来）
 *    PSC   = 71      → 72MHz / (71+1) = 1MHz，1 计数 = 1us
 *    ARR   = 19999   → 1MHz / (19999+1) = 50Hz，周期 20ms
 *
 *  舵机脉宽标准：
 *    0.5ms  →   0°
 *    1.5ms  →  90°
 *    2.5ms  → 180°
 *
 *  所以 CCR3 取 500 ~ 2500，线性映射到 0° ~ 180°。
 *
 *  注意：TIM4 是独立定时器，与 LED 用的 TIM2（10kHz）互不干扰。
 * ============================================================
 */

#define SERVO_MIN_PULSE    500     /* 0.5ms  → 0°   */
#define SERVO_MAX_PULSE    2500    /* 2.5ms  → 180° */
#define SERVO_ANGLE_RANGE  180     /* 角度范围        */

static uint8_t lock_stage = 0;

/**
 * @brief  初始化舵机 PWM
 */
void Servo_Init(void)
{
    /* 先设置中间位置：1500 us */
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, 1500);

    /* 再启动 TIM4_CH4 PWM */
    if (HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_Delay(500);
}

void Servo_SetAngle(uint8_t angle)
{
    if (angle > SERVO_ANGLE_RANGE) angle = SERVO_ANGLE_RANGE;

    uint16_t pulse = SERVO_MIN_PULSE + (uint16_t)((SERVO_MAX_PULSE - SERVO_MIN_PULSE) * angle / SERVO_ANGLE_RANGE);

    // 通道改成 CHANNEL_4
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, pulse);
}

/**
 * @brief  关锁：舵机转到 0°
 */
void Servo_Lock(void)
{
    Servo_SetAngle(0);
    lock_stage = 0;
}

/**
 * @brief  开锁：舵机转到 180°
 */
void Servo_Unlock(void)
{
    Servo_SetAngle(180);
    lock_stage = 1;
}

uint8_t Servo_GetStage()
{
	return lock_stage;
}
