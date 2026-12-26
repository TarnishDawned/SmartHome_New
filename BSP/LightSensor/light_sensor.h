#ifndef __LIGHT_SENSOR_H
#define __LIGHT_SENSOR_H

#include "main.h"
#include <stdint.h>

#define LIGHT_ADC_MAX       4095.0f
#define LIGHT_VREF          3.3f
#define LIGHT_FILTER_SIZE   10

void LightSensor_Init(ADC_HandleTypeDef *hadc);
void LightSensor_Update(void);
uint16_t LightSensor_GetRaw(void);
float LightSensor_GetVoltage(void);
float LightSensor_GetPercent(void);

#endif
