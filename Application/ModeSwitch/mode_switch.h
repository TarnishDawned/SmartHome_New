#ifndef MODE_SWITCH_H
#define MODE_SWITCH_H

#include <stdint.h>

#define MODE_AUTO            0
#define MODE_MANUAL          1

extern volatile uint8_t control_mode;

#endif
