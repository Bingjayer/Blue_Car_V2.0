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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Bluetooth.h"
#include "L298N.h"
#include "PID.h"
#include "protocol.h"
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

uint8_t RxBuffer;  // 串口接收缓冲区
char TxBuffer[50]; // 串口发送缓冲区
uint8_t count = 0;
uint8_t count_time = 1;
volatile uint8_t pid_data_ready = 0;

PID_TypeDef pid_left;  // 左轮 PID 控制器
PID_TypeDef pid_right; // 右轮 PID 控制器

int32_t left_encoder_f;
int32_t right_encoder_f;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_USART1_UART_Init();
  MX_TIM6_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  // 启动 PWM
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); // 启动 IN1
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2); // 启动 IN2
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3); // 启动 IN3
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4); // 启动 IN4

  HAL_TIM_Encoder_Start(&htim5, TIM_CHANNEL_ALL); // 左轮编码器
  HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL); // 右轮编码器

  // 启动串口中断接收
  HAL_UART_Receive_IT(&huart1, &RxBuffer, 1); // 启动接收中断

  HAL_TIM_Base_Start_IT(&htim6); // 启动 TIM6 中断

  // protocol_init(); // 初始化协议

  PID_Init(&pid_right, 2.074f, 0.450f, 0.118f); // R:2.074  0.450  0.118
  PID_Init(&pid_left, 2.341f, 0.500f, 0.124f);  // L:2.341  0.500  0.124

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    // receiving_process(); // 处理接收的数据帧
    if (pid_data_ready == 1)
    {
      // set_computer_value(SEND_FACT_CMD, CURVES_CH1, &left_encoder_f, 1);  // 发送左轮编码器值
      // set_computer_value(SEND_FACT_CMD, CURVES_CH2, &right_encoder_f, 1); // 发送右轮编码器值

      sprintf(TxBuffer, "Left Encoder: %d, Right Encoder: %d\r\n", left_encoder_f, right_encoder_f);
      HAL_UART_Transmit(&huart1, (uint8_t *)TxBuffer, strlen(TxBuffer), 200); // 发送调试信息

      pid_data_ready = 0;
    }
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

// 串口接收完成回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    Car_Control(RxBuffer, &pid_left, &pid_right);
    // protocol_data_recv(&RxBuffer, 1); // 处理接收到的数据

    HAL_UART_Receive_IT(&huart1, &RxBuffer, 1);
  }
}

// 定时器周期溢出回调函数 (PID 控制核心)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  // 判断是否是PID 定时器 TIM6
  if (htim->Instance == TIM6)
  {
    count++;

    if (count == count_time)
    {
      // 注意：TIM5是32位，TIM4是16位，需要强制类型转换为有符号数
      int32_t right_encoder_count = (int32_t)__HAL_TIM_GET_COUNTER(&htim5);
      int32_t left_encoder_count = -(int16_t)__HAL_TIM_GET_COUNTER(&htim4);

      __HAL_TIM_SET_COUNTER(&htim5, 0);
      __HAL_TIM_SET_COUNTER(&htim4, 0);

      int16_t left_pwm = PID_Calculate(&pid_left, (float)left_encoder_count);
      int16_t right_pwm = PID_Calculate(&pid_right, (float)right_encoder_count);

      // sprintf(TxBuffer, "Left PWM: %d, Right PWM: %d\r\n", left_pwm, right_pwm);
      //  HAL_UART_Transmit(&huart1, (uint8_t *)TxBuffer, strlen(TxBuffer), 200); // 发送调试信息

      left_encoder_f = (int32_t)left_encoder_count;
      right_encoder_f = (int32_t)right_encoder_count;

      Set_Motor_PWM(left_pwm, right_pwm);

      pid_data_ready = 1; // 标记PID数据已准备好

      count = 0; // 重置计数器
    }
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

#ifdef  USE_FULL_ASSERT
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
