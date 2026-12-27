#ifndef KEY_COMMAND_HANDLE_H
#define KEY_COMMAND_HANDLE_H

#include <stdint.h>

#define KEY_DEBOUNCE_MS       200

extern volatile uint8_t key_event;

void KeyCommandHandle_Control();

#endif
