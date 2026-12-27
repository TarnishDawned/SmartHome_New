#ifndef LOCK_COMMAND_HANDLE_H
#define LOCK_COMMAND_HANDLE_H

#define LOCK_SHOW_MS          2000 /* 门锁状态显示持续时间 */

extern volatile uint8_t lock_cmd;
extern volatile uint32_t lock_display_until;

void LockCommandHandle_Control();

#endif

