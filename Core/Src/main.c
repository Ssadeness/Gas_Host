/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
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
#include "crc.h"
#include "dma.h"
#include "iwdg.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "lcd.h"
#include "lcd_init.h"
#include "ugui.h"
#include "window.h"
#include "button.h"
#include "checkbox.h"
#include "textbox.h"
#include "led7seg.h"
#include "stdio.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* USER CODE END 0 */
#define MAX_OBJECTS 10
UG_GUI myGUI;
UG_WINDOW preheat;
UG_BUTTON button_1;
UG_BUTTON button_2;
UG_BUTTON button_3;
UG_CHECKBOX checkbox_1;
UG_LED7SEG led7seg1;
UG_TEXTBOX textbox1;
UG_OBJECT obj_buffer_wnd_1[MAX_OBJECTS];
/**
 * @brief  The application entry point.
 * @retval int
 */
/* USER CODE BEGIN 4 */
void window_1_callback(UG_MESSAGE *msg)
{
  if (msg->type == MSG_TYPE_OBJECT)
  {
    if (msg->id == OBJ_TYPE_BUTTON)
    {
      switch (msg->sub_id)
      {
        // case BTN_ID_0:
        //     UG_WindowSetTitleColor(&window_1,C_RED);
        //     break;
        // case BTN_ID_1:
        //     UG_WindowSetTitleColor(&window_1,C_GOLD);
        //     break;
        // case BTN_ID_2:
        //     UG_Led7segSetShow(&window_1,L7S_ID_0,0,'0');
        //     UG_Led7segSetShow(&window_1,L7S_ID_0,1,'9');
        //     UG_Led7segSetShow(&window_1,L7S_ID_0,2,'5');
        //     UG_Led7segSetDot(&window_1,L7S_ID_0,1,L7S_NO_DOT);
        //     UG_Led7segSetDot(&window_1,L7S_ID_0,2,L7S_DOT);
        //     break;
      }
    }
  }
}
uint8_t cnt = 0;
uint8_t num = 0;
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
  // MX_CRC_Init();
  // MX_IWDG_Init();
  MX_SPI1_Init();
  // MX_USART1_UART_Init();
  // MX_USART2_UART_Init();
  // MX_USART3_UART_Init();
  // MX_TIM6_Init();
  // MX_TIM7_Init();
  /* USER CODE BEGIN 2 */
  LCD_Init();
  UG_Init(&myGUI, _HW_DrawPoint, LCD_W, LCD_H);
  UG_FontSelect(&FONT_12X20);

  /* Register Hardware accelerator */
  UG_DriverRegister(DRIVER_DRAW_LINE, (void *)_HW_DrawLine);
  UG_DriverRegister(DRIVER_FILL_FRAME, (void *)_HW_FillFrame);
  UG_DriverEnable(DRIVER_DRAW_LINE);
  UG_DriverEnable(DRIVER_FILL_FRAME);

  UG_FillScreen(C_DEEP_SKY_BLUE);
  UG_WindowCreate(&preheat, obj_buffer_wnd_1, MAX_OBJECTS, window_1_callback);
  // UG_WindowSetStyle(&preheat, WND_STYLE_SHOW_TITLE);
  UG_WindowSetTitleColor(&preheat, C_DEEP_SKY_BLUE);
  UG_WindowSetTitleText(&preheat, "正在预热");
  UG_WindowSetTitleHeight(&preheat, 50);
  UG_WindowSetTitleTextAlignment(&preheat, ALIGN_CENTER);
  UG_WindowResize(&preheat, 25, 25, 215, 215);
  // UG_WindowSetTitleTextFont(&window_1, &FONT_12X20);
  UG_WindowSetTitleTextFont_GB2312(&preheat, &FONT_GB2312_36X36);

 // UG_Led7segCreate(&preheat, &led7seg1, L7S_ID_0, 3, 10, 20, 150, 100);
  //UG_Led7segSetStyle(&preheat, L7S_ID_0, L7S_STYLE_ADVANCED);
  //UG_Led7segSetBackColor(&preheat, L7S_ID_0, C_DARK_GRAY);
 // UG_Led7segSetForeColor(&preheat, L7S_ID_0, C_GREEN);
 // UG_Led7segSetShow(&preheat, L7S_ID_0, 0, 1);
 // UG_Led7segSetShow(&preheat, L7S_ID_0, 1, 2);
 // UG_Led7segSetShow(&preheat, L7S_ID_0, 2, 1);
  //UG_Led7segSetZeroBlank(&preheat, L7S_ID_0, 0, L7S_ZERO_BLANKING);
 // UG_Led7segSetZeroBlank(&preheat, L7S_ID_0, 1, L7S_ZERO_BLANKING);
  //UG_Led7segSetZeroBlank(&preheat, L7S_ID_0, 2, L7S_NO_ZERO_BLANKING);
	
	
  // UG_Led7segSetDot(&preheat, L7S_ID_0, 1, L7S_DOT);
  UG_TextboxCreate(&preheat, &textbox1, CHB_ID_0, 10, 20, 150, 100);
  UG_TextboxSetFont(&preheat, CHB_ID_0, &FONT_32X53);
  UG_TextboxSetFont_GB2312(&preheat, CHB_ID_0, &FONT_32X53);
  UG_TextboxSetForeColor(&preheat, CHB_ID_0, C_WHITE);
  UG_TextboxSetBackColor(&preheat, CHB_ID_0, C_DARK_GRAY);
  UG_TextboxSetText(&preheat, CHB_ID_0, "120");
 // UG_TextboxShow(&preheat, CHB_ID_0);
  // 显示并刷新
  // UG_Led7segShow(&preheat, L7S_ID_0);
  /* Show Window 1 */
  UG_WindowShow(&preheat);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    HAL_Delay(10); // 没有按键按下的时候
    if (++cnt >= 50)
    {
      cnt = 0;
      num++;
      char str[16];                    // 缓冲区，足够存储 short 范围（-32768 到 32767）的字符串
      sprintf(str, "%d", num);         // 将 short 转换为十进制字符串
      UG_TextboxSetText(&preheat, CHB_ID_0, str); // 设置到文本框
      //  UG_Led7segSetShow(&preheat, L7S_ID_0, 2, num);
    }
    UG_Update(); // 刷新窗口显示，在主程序或中断中定时进行
    /* USER CODE END WHILE */
    // LCD_Fill(0, 0, LCD_W, LCD_H, BLUE);
    // HAL_Delay(1000);
    // LCD_Fill(0, 0, LCD_W, LCD_H, BLUE);
    // HAL_Delay(1000);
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

  /** Configure the main internal regulator output voltage
   */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 16;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
