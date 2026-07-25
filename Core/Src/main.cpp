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
#include <DRV2605L.h>
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

//#include "globals.h"
#include "math.h"
#include "stdio.h"
#include "stdarg.h"
#include "string.h"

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
extern TIM_HandleTypeDef htim3;
extern DMA_HandleTypeDef hdma_tim3_ch3;

extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_usart2_tx;

//UART DEBUG buffer
char tx_buff[64]; //dont delete me

// One-shot power-on test for a 3 V ERM. Library B is the starting choice for
// a fast motor (roughly 40-60 ms rise and 5-15 ms brake time).
#define DRV2605L_PLAY_ALL 1
//DRV2605L haptic(&hi2c1, DRV2605L::Actuator::ERM, DRV2605L::Library::ErmB);
DRV2605L haptic(&hi2c1, DRV2605L::Actuator::LRA, DRV2605L::Library::Lra);
HAL_StatusTypeDef haptic_status = HAL_ERROR;

// A useful survey of short, strong ERM effects. The loop plays one every 2 s.
const DRV2605L::Effect haptic_test_effects[] = {
    DRV2605L::Effect::StrongClick100,
    DRV2605L::Effect::SharpClick100,
    DRV2605L::Effect::DoubleClick100,
    DRV2605L::Effect::TripleClick100,
    DRV2605L::Effect::StrongClick1_100,
    DRV2605L::Effect::SharpTick1_100,
    DRV2605L::Effect::ShortDoubleClickStrong100,
    DRV2605L::Effect::ShortDoubleSharpTick100,
    DRV2605L::Effect::PulsingSharp1_100
};
uint8_t haptic_test_index = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
HAL_StatusTypeDef uartDebugPrint(const char *format, ...);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// Formats into the existing UART DMA buffer. Wait for the preceding DMA
// transfer before reusing tx_buff so serial messages cannot corrupt each other.
HAL_StatusTypeDef uartDebugPrint(const char *format, ...) {
  const uint32_t start = HAL_GetTick();
  while (HAL_UART_GetState(&huart2) != HAL_UART_STATE_READY) {
    if ((HAL_GetTick() - start) >= 100U) {
      return HAL_TIMEOUT;
    }
  }

  va_list args;
  va_start(args, format);
  const int length = vsnprintf(tx_buff, sizeof(tx_buff), format, args);
  va_end(args);

  if (length < 0) {
    return HAL_ERROR;
  }

  const uint16_t transmitLength = static_cast<uint16_t>(
      length < static_cast<int>(sizeof(tx_buff)) ? length : sizeof(tx_buff) - 1U);
  return HAL_UART_Transmit_DMA(&huart2,
                               reinterpret_cast<const uint8_t *>(tx_buff),
                               transmitLength);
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
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_SPI1_Init();
  MX_USART2_UART_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(10);


  haptic_status = haptic.begin();
  //debug to serial
  uartDebugPrint("Connect3d\r\n");
  uartDebugPrint("DRV2605L: ERM, rated 3V, I2C1 addr 0x5A\r\n");
  uartDebugPrint("Library B: rise 40-60ms, brake 5-15ms\r\n");
  uartDebugPrint("Startup boost: ON, init status: %d\r\n",
                 static_cast<int>(haptic_status));

//create custom sequences:
//  uint8_t pattern[] = {
//      4,          // Sharp Click 100%
//      0x80 | 5,   // wait 50 ms
//      24,         // Sharp Tick 100%
//      0           // end
//  };
//
//  haptic.loadSequence(pattern, sizeof(pattern));
//  haptic.play();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
		#define EFFECT_LIBRARY_START 1
		#define EFFECT_LIBRARY_END 123
    uint8_t effectNumber = EFFECT_LIBRARY_START;

    while (1) {
#if DRV2605L_PLAY_ALL
  if (haptic_status == HAL_OK) {

  	uartDebugPrint("DRV2605L effect: %u\r\n", static_cast<unsigned int>(effectNumber));
    haptic_status = haptic.playEffect(effectNumber);

    effectNumber++;
    if (effectNumber >= EFFECT_LIBRARY_END) {
    	effectNumber = EFFECT_LIBRARY_START;
    }

    HAL_Delay(2000);
  }
#else

  if (haptic_status == HAL_OK) {
    const uint8_t effectNumber = static_cast<uint8_t>(haptic_test_effects[haptic_test_index]);
    uartDebugPrint("DRV2605L effect: %u\r\n", static_cast<unsigned int>(effectNumber));
    haptic_status = haptic.playEffect(effectNumber);
    ++haptic_test_index;
    if (haptic_test_index >= sizeof(haptic_test_effects) / sizeof(haptic_test_effects[0])) {
      haptic_test_index = 0;
    }
    HAL_Delay(2000);
  }
#endif

    /* USER CODE END WHILE */
  }
    /* USER CODE BEGIN 3 */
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
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 144;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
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
