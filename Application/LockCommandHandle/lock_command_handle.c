#include "Servo/servo.h"
#include "usart.h"
#include "string.h"
#include "LockCommandHandle/lock_command_handle.h"
#include "SerialCommandHandle/serial_command_handle.h"

#include <stdint.h>

volatile uint8_t lock_cmd = 0;
volatile uint32_t lock_display_until = 0;

void LockCommandHandle_Control()
{
    if (lock_cmd == 1)
    {
        lock_cmd = 0;
        Servo_Unlock();
        lock_display_until = HAL_GetTick() + LOCK_SHOW_MS;

        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:LOCK=OPEN\r\n", (uint16_t)strlen("OK:LOCK=OPEN\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (lock_cmd == 2)
    {
        lock_cmd = 0;
        Servo_Lock();
        lock_display_until = HAL_GetTick() + LOCK_SHOW_MS;

        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:LOCK=CLOSE\r\n", (uint16_t)strlen("OK:LOCK=CLOSE\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
}
