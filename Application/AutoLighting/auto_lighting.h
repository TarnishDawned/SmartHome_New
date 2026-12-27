#ifndef AUTO_LIGHTING_H
#define AUTO_LIGHTING_H

#include <stdint.h>

#define LIGHT_AUTO_ON_PERCENT 30.0f /* 低于该光照开启自动照明 */
#define LIGHT_ALARM_PERCENT   10.0f /* 低于该光照触发报警 */

void AutoLighting_Control();

#endif
