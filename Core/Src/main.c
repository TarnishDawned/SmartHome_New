/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "LockCommandHandle/lock_command_handle.h"
#include "AutoLighting/auto_lighting.h"
#include "OledDisplay/oled_display.h"
#include "SerialCommandHandle/serial_command_handle.h"
#include "KeyCommandHandle/key_command_handle.h"

#include "OLED/oled.h"
#include "AHT20/aht20.h"
#include "LightSensor/light_sensor.h"
#include "LED/led_pwm.h"
#include "Buzzer/buzzer.h"
#include "Servo/servo.h"
#include "kkrtc/kk_rtc.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart == &huart1) {
        if (Size < UART_RX_BUF_SIZE) {
            receive_data[Size] = '\0';
        } else {
            receive_data[UART_RX_BUF_SIZE - 1] = '\0';
        }

        uart_get_flag = 1;

        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, receive_data, UART_RX_DMA_SIZE);
        if (huart->Instance == USART1 && huart->hdmarx != NULL)
        {
            __HAL_DMA_DISABLE_IT(huart->hdmarx, DMA_IT_HT);
        }
    }
}

/**
  * @brief  串口 DMA 发送完成回调，清忙标志。
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart == &huart1)
    {
        uart_tx_busy = 0;
    }
}

/**
  * @brief  串口错误回调，清忙标志并重启 DMA 接收。
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart == &huart1)
    {
        uart_tx_busy = 0;

        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, receive_data, UART_RX_DMA_SIZE);
        if (huart->Instance == USART1 && huart->hdmarx != NULL)
        {
            __HAL_DMA_DISABLE_IT(huart->hdmarx, DMA_IT_HT);
        }
    }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_ADC1_Init();
  MX_RTC_Init();
  MX_TIM2_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  /* 清除上电瞬间因电源抖动产生的外部中断挂起标志 */
  __HAL_GPIO_EXTI_CLEAR_IT(PageDown_Pin);
  __HAL_GPIO_EXTI_CLEAR_IT(PageUp_Pin);
  __HAL_GPIO_EXTI_CLEAR_IT(Lock_Pin);
  __HAL_GPIO_EXTI_CLEAR_IT(Unlock_Pin);

  /* 使能备份域访问，才能读写 BKP 寄存器 */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_RCC_BKP_CLK_ENABLE();
  HAL_PWR_EnableBkUpAccess();

  /* RTC 初始化 */
  KK_RTC_Init();

  HAL_Delay(50);

  OLED_Init();
  AHT20_Init();
  LightSensor_Init(&hadc1);
  LED_PWM_Init();
  Buzzer_Init();
  Servo_Init();

  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, receive_data, UART_RX_DMA_SIZE);
  if (huart1.hdmarx != NULL)
  {
      __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  // 串口命令处理
	  SerialCommandHandle_Control();

	  // 门锁命令处理
	  LockCommandHandle_Control();

	  // 按键处理
	  KeyCommandHandle_Control();

	  // 光照处理
	  AutoLighting_Control();

	  // OLED处理
	  OledDisplay_PageDisplay();
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC|RCC_PERIPHCLK_ADC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    static uint32_t tick_page_down = 0;
    static uint32_t tick_page_up   = 0;
    static uint32_t tick_lock      = 0;
    static uint32_t tick_unlock    = 0;
    uint32_t now = HAL_GetTick();

    if (GPIO_Pin == PageDown_Pin)           /* PB0：下一页 */
    {
        /* 防毛刺：如果是高电平，说明是误触发，直接退出 */
        if (HAL_GPIO_ReadPin(PageDown_GPIO_Port, PageDown_Pin) == GPIO_PIN_SET) return;
        /* 消抖：200ms 内只响应一次 */
        if (now - tick_page_down < KEY_DEBOUNCE_MS) return;

        tick_page_down = now;
        key_event = 1;
    }
    else if (GPIO_Pin == PageUp_Pin)        /* PA7：上一页 */
    {
        if (HAL_GPIO_ReadPin(PageUp_GPIO_Port, PageUp_Pin) == GPIO_PIN_SET) return;
        if (now - tick_page_up < KEY_DEBOUNCE_MS) return;

        tick_page_up = now;
        key_event = 2;
    }
    else if (GPIO_Pin == Lock_Pin)          /* PA5：关锁 */
    {
        if (HAL_GPIO_ReadPin(Lock_GPIO_Port, Lock_Pin) == GPIO_PIN_SET) return;
        if (now - tick_lock < KEY_DEBOUNCE_MS) return;

        tick_lock = now;
        lock_cmd = 2;
    }
    else if (GPIO_Pin == Unlock_Pin)        /* PA6：开锁 */
    {
        if (HAL_GPIO_ReadPin(Unlock_GPIO_Port, Unlock_Pin) == GPIO_PIN_SET) return;
        if (now - tick_unlock < KEY_DEBOUNCE_MS) return;

        tick_unlock = now;
        lock_cmd = 1;
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
