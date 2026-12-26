#include "light_sensor.h"

static ADC_HandleTypeDef *s_hadc;
static uint16_t s_raw;
static float s_voltage;
static float s_percent;

static uint16_t filter_buf[LIGHT_FILTER_SIZE];
static uint8_t  filter_idx = 0;
static uint32_t filter_sum = 0;

static uint16_t LightSensor_ReadRawOnce(void)
{
    uint16_t adc_value = 0;

    HAL_ADC_Start(s_hadc);
    if (HAL_ADC_PollForConversion(s_hadc, 10) == HAL_OK)
    {
        adc_value = HAL_ADC_GetValue(s_hadc);
    }
    HAL_ADC_Stop(s_hadc);

    return adc_value;
}

void LightSensor_Init(ADC_HandleTypeDef *hadc)
{
    s_hadc = hadc;

    // 若你的HAL库支持，先校准一次
    HAL_ADCEx_Calibration_Start(s_hadc);

    // 初始化滤波缓冲区
    for (uint8_t i = 0; i < LIGHT_FILTER_SIZE; i++)
    {
        filter_buf[i] = LightSensor_ReadRawOnce();
        filter_sum += filter_buf[i];
    }
}

void LightSensor_Update(void)
{
    uint16_t raw = LightSensor_ReadRawOnce();

    // 滑动平均滤波
    filter_sum -= filter_buf[filter_idx];
    filter_buf[filter_idx] = raw;
    filter_sum += raw;

    filter_idx++;
    if (filter_idx >= LIGHT_FILTER_SIZE)
    {
        filter_idx = 0;
    }

    s_raw = filter_sum / LIGHT_FILTER_SIZE;

    // ADC转电压
    s_voltage = (float)s_raw * LIGHT_VREF / LIGHT_ADC_MAX;

    // 转成相对光照百分比 0~100%
    s_percent = (LIGHT_ADC_MAX - (float)s_raw) * 100.0f / LIGHT_ADC_MAX;
    if (s_percent > 100.0f)
    {
        s_percent = 100.0f;
    }
}

uint16_t LightSensor_GetRaw(void)
{
    return s_raw;
}

float LightSensor_GetVoltage(void)
{
    return s_voltage;
}

float LightSensor_GetPercent(void)
{
    return s_percent;
}
