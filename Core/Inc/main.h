/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define KEYPAD_CLK_Pin GPIO_PIN_13
#define KEYPAD_CLK_GPIO_Port GPIOC
#define KEYPAD_RX_Pin GPIO_PIN_14
#define KEYPAD_RX_GPIO_Port GPIOC
#define PIX_MOTION_Pin GPIO_PIN_15
#define PIX_MOTION_GPIO_Port GPIOC
#define PIX_MOTION_EXTI_IRQn EXTI15_10_IRQn
#define PIX_RST_Pin GPIO_PIN_0
#define PIX_RST_GPIO_Port GPIOA
#define WHL_DOWN_EXTI4_Pin GPIO_PIN_4
#define WHL_DOWN_EXTI4_GPIO_Port GPIOA
#define WHL_DOWN_EXTI4_EXTI_IRQn EXTI4_IRQn
#define WHL_LEFT_EXTI5_Pin GPIO_PIN_5
#define WHL_LEFT_EXTI5_GPIO_Port GPIOA
#define WHL_LEFT_EXTI5_EXTI_IRQn EXTI9_5_IRQn
#define WHL_UP_EXTI6_Pin GPIO_PIN_6
#define WHL_UP_EXTI6_GPIO_Port GPIOA
#define WHL_UP_EXTI6_EXTI_IRQn EXTI9_5_IRQn
#define WHL_RIGHT_EXTI7_Pin GPIO_PIN_7
#define WHL_RIGHT_EXTI7_GPIO_Port GPIOA
#define WHL_RIGHT_EXTI7_EXTI_IRQn EXTI9_5_IRQn
#define RGB_TIM3_3_Pin GPIO_PIN_0
#define RGB_TIM3_3_GPIO_Port GPIOB
#define LED_GREEN_Pin GPIO_PIN_12
#define LED_GREEN_GPIO_Port GPIOB
#define LED_BLUE_Pin GPIO_PIN_13
#define LED_BLUE_GPIO_Port GPIOB
#define LED_WHITE_Pin GPIO_PIN_14
#define LED_WHITE_GPIO_Port GPIOB
#define LED_RED_Pin GPIO_PIN_15
#define LED_RED_GPIO_Port GPIOB
#define WHL_BTN_EXTI8_Pin GPIO_PIN_8
#define WHL_BTN_EXTI8_GPIO_Port GPIOA
#define WHL_BTN_EXTI8_EXTI_IRQn EXTI9_5_IRQn
#define MOUSE_BTN_RIGHT_EXTI9_Pin GPIO_PIN_9
#define MOUSE_BTN_RIGHT_EXTI9_GPIO_Port GPIOA
#define MOUSE_BTN_RIGHT_EXTI9_EXTI_IRQn EXTI9_5_IRQn
#define MOUSE_BTN_LEFT_EXIT10_Pin GPIO_PIN_10
#define MOUSE_BTN_LEFT_EXIT10_GPIO_Port GPIOA
#define MOUSE_BTN_LEFT_EXIT10_EXTI_IRQn EXTI15_10_IRQn
#define SPI1_CS_Pin GPIO_PIN_15
#define SPI1_CS_GPIO_Port GPIOA
#define OLED_RST_Pin GPIO_PIN_8
#define OLED_RST_GPIO_Port GPIOB
#define KEYPAD_LD_Pin GPIO_PIN_9
#define KEYPAD_LD_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
