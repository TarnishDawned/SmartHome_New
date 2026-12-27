#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "usart.h"

#include "serial_command_handle.h"
#include "AHT20/aht20.h"
#include "LockCommandHandle/lock_command_handle.h"
#include "kkrtc/kk_rtc.h"
#include "LED/led_pwm.h"
#include "OledDisplay/oled_display.h"
#include "Buzzer/buzzer.h"
#include "Servo/servo.h"
#include "LightSensor/light_sensor.h"
#include "ModeSwitch/mode_switch.h"

uint8_t          receive_data[UART_RX_BUF_SIZE];
volatile uint8_t uart_get_flag = 0;         /* 1=收到一帧待处理 */
volatile uint8_t uart_tx_busy = 0;          /* 1=DMA 正在发送 */
float g_temp  = 0.0f;
float g_humi  = 0.0f;

static void UART_HandleCommand(uint8_t *cmd)
{
    static char tx[128];

    if (cmd == NULL)
    {
        return;
    }

    /* ---------- 查询类 ---------- */
    if (strncmp((char *)cmd, "GET TEMP", 8) == 0)
    {
        if (!uart_tx_busy)
        {
            int n = sprintf(tx, "OK:T=%.2f\r\n", g_temp);
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "GET HUMI", 8) == 0)
    {
        if (!uart_tx_busy)
        {
            int n = sprintf(tx, "OK:H=%.2f\r\n", g_humi);
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "GET LIGHT", 9) == 0)
    {
        if (!uart_tx_busy)
        {
            int n = sprintf(tx, "OK:L=%d\r\n", (int)(LightSensor_GetPercent() + 0.5f));
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "GET TIME", 8) == 0)
    {
        if (!uart_tx_busy)
        {
            struct tm *t = KK_RTC_GetTime();
            int n = sprintf(tx, "OK:%04d-%02d-%02d %02d:%02d:%02d\r\n",
                            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
                            t->tm_hour, t->tm_min, t->tm_sec);
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "GET", 3) == 0 && (cmd[3] == '\0' || cmd[3] == '\r' || cmd[3] == '\n' || cmd[3] == ' '))
    {
        if (!uart_tx_busy)
        {
            struct tm *t = KK_RTC_GetTime(); /* 获取时间 */
            int n = sprintf(tx, "OK:T=%.2f,H=%.2f,L=%d,LED=%d,ALM=%d,LOCK=%d,MODE=%s,TIME=%04d-%02d-%02d %02d:%02d:%02d\r\n",
                            g_temp, g_humi, (int)(LightSensor_GetPercent() + 0.5f),
                            LED_GetBrightness(), Buzzer_GetStage(), Servo_GetStage(),
                            (control_mode == MODE_AUTO) ? "AUTO" : "MANUAL",
                            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
                            t->tm_hour, t->tm_min, t->tm_sec);
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }

    /* ---------- 控制类 ---------- */
    else if (strncmp((char *)cmd, "MODE AUTO", 9) == 0 &&
             (cmd[9] == '\0' || cmd[9] == '\r' ||
              cmd[9] == '\n' || cmd[9] == ' '))
    {
        control_mode = MODE_AUTO;

        if (!uart_tx_busy)
        {
            const char *msg = "OK:MODE=AUTO\r\n";
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)msg,
                                      (uint16_t)strlen(msg)) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "MODE MANUAL", 11) == 0 &&
             (cmd[11] == '\0' || cmd[11] == '\r' ||
              cmd[11] == '\n' || cmd[11] == ' '))
    {
        control_mode = MODE_MANUAL;

        if (!uart_tx_busy)
        {
            const char *msg = "OK:MODE=MANUAL\r\n";
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)msg,
                                      (uint16_t)strlen(msg)) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "LED ON", 6) == 0)
    {
        LED_SetBrightness(100);

        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:LED=100\r\n",(uint16_t)strlen("OK:LED=100\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "LED OFF", 7) == 0)
    {
        LED_SetBrightness(0);

        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:LED=0\r\n",(uint16_t)strlen("OK:LED=0\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "LED ", 4) == 0)
    {
        int v = atoi((char *)cmd + 4);

        if (v < 0)
        {
            v = 0;
        }
        if (v > 100)
        {
            v = 100;
        }

        LED_SetBrightness((uint8_t)v);

        if (!uart_tx_busy)
        {
            int n = sprintf(tx, "OK:LED=%d\r\n", v);
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "BUZZER ON", 9) == 0)
    {
        Buzzer_On();

        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:BUZZER=1\r\n",(uint16_t)strlen("OK:BUZZER=1\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "BUZZER OFF", 10) == 0)
    {
        Buzzer_Off();

        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:BUZZER=0\r\n",(uint16_t)strlen("OK:BUZZER=0\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
    else if (strncmp((char *)cmd, "PAGE ", 5) == 0)
    {
        int p = atoi((char *)cmd + 5);

        if (p >= (int)PAGE_TEMP_HUMI && p <= (int)PAGE_MODE)
        {
            display_page = (uint8_t)p;

            if (!uart_tx_busy)
            {
                int n = sprintf(tx, "OK:PAGE=%d\r\n", p);
                uart_tx_busy = 1;
                if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)tx, (uint16_t)n) != HAL_OK)
                {
                    uart_tx_busy = 0;
                }
            }
        }
        else
        {
            if (!uart_tx_busy)
            {
                uart_tx_busy = 1;
                if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"ERR:BAD ARG\r\n",(uint16_t)strlen("ERR:BAD ARG\r\n")) != HAL_OK)
                {
                    uart_tx_busy = 0;
                }
            }
        }
    }

    /* ---------- 设置类 ---------- */
    else if (strncmp((char *)cmd, "TIME ", 5) == 0)
    {
        int hh = 0, mm = 0, ss = 0;

        if (sscanf((char *)cmd + 5, "%d:%d:%d", &hh, &mm, &ss) == 3 &&
            hh >= 0 && hh <= 23 &&
            mm >= 0 && mm <= 59 &&
            ss >= 0 && ss <= 59)
        {
            /* 复制当前的时间结构体，只改时分秒 */
            struct tm t = *KK_RTC_GetTime();
            t.tm_hour = (uint8_t)hh;
            t.tm_min  = (uint8_t)mm;
            t.tm_sec  = (uint8_t)ss;

            /* 写入 RTC */
            KK_RTC_SetTime(&t);

            if (!uart_tx_busy)
            {
                uart_tx_busy = 1;
                if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:TIME SET\r\n",(uint16_t)strlen("OK:TIME SET\r\n")) != HAL_OK)
                {
                    uart_tx_busy = 0;
                }
            }
        }
        else
        {
            if (!uart_tx_busy)
            {
                uart_tx_busy = 1;
                if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"ERR:BAD ARG\r\n",(uint16_t)strlen("ERR:BAD ARG\r\n")) != HAL_OK)
                {
                    uart_tx_busy = 0;
                }
            }
        }
    }
    else if (strncmp((char *)cmd, "DATE ", 5) == 0)
    {
        int yy = 0, mm = 0, dd = 0;

        // 解析格式：DATE 26-05-20
        if (sscanf((char *)cmd + 5, "%d-%d-%d", &yy, &mm, &dd) == 3 &&
            yy >= 0 && yy <= 99 &&
            mm >= 1 && mm <= 12 &&
            dd >= 1 && dd <= 31)
        {
            /* 复制当前时间，只改年月日 */
            struct tm t = *KK_RTC_GetTime();
            t.tm_year = (yy + 100); /* 例如输入 26，2026-1900 = 126，所以 yy+100 */
            t.tm_mon  = (mm - 1);   /* 月份 0-11 */
            t.tm_mday = dd;

            KK_RTC_SetTime(&t);     /* 底层 mktime 会自动算好星期和闰年 */

            if (!uart_tx_busy)
            {
                uart_tx_busy = 1;
                if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"OK:DATE SET\r\n",(uint16_t)strlen("OK:DATE SET\r\n")) != HAL_OK)
                {
                    uart_tx_busy = 0;
                }
            }
        }
        else
        {
            if (!uart_tx_busy)
            {
                uart_tx_busy = 1;
                if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"ERR:BAD ARG\r\n",(uint16_t)strlen("ERR:BAD ARG\r\n")) != HAL_OK)
                {
                    uart_tx_busy = 0;
                }
            }
        }
    }

    /* ---------- 未知命令 ---------- */
    else
    {
        if (!uart_tx_busy)
        {
            uart_tx_busy = 1;
            if (HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"ERR:UNKNOWN CMD\r\n",(uint16_t)strlen("ERR:UNKNOWN CMD\r\n")) != HAL_OK)
            {
                uart_tx_busy = 0;
            }
        }
    }
}

void SerialCommandHandle_Control()
{
	if (uart_get_flag)
	{
	    uart_get_flag = 0;

	    /* 查询前刷新一次温湿度，保证 GET 返回最新值 */
	    AHT20_Measure();
	    float temp_read = AHT20_Temperature();
	    float humi_read = AHT20_Humidity();

	    if (temp_read > -40.0f && temp_read < 80.0f && humi_read >= 0.0f && humi_read <= 100.0f)
	    {
	        g_temp = temp_read;
	        g_humi = humi_read;
	    }
	    else
	    {
	        g_temp = -999.0f;
	        g_humi = -999.0f;
	    }

	    if (strncmp((char *)receive_data, "LOCK OPEN", 9) == 0)
	    {
	        lock_cmd = 1;
	    }
	    else if (strncmp((char *)receive_data, "LOCK CLOSE", 10) == 0)
	    {
	        lock_cmd = 2;
	    }
	    else
	    {
	        UART_HandleCommand(receive_data);
	    }
	}
}
