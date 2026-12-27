#ifndef SERIAL_COMMAND_HANDLE_H
#define SERIAL_COMMAND_HANDLE_H

#define UART_RX_BUF_SIZE      51
#define UART_RX_DMA_SIZE      50

extern uint8_t receive_data[UART_RX_BUF_SIZE];
extern volatile uint8_t uart_get_flag;         /* 1=收到一帧待处理 */
extern volatile uint8_t uart_tx_busy;

void SerialCommandHandle_Control();

#endif
