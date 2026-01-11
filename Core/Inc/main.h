/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#define U12_in1_Pin GPIO_PIN_4
#define U12_in1_GPIO_Port GPIOE
#define U12_PWM_PIN_Pin GPIO_PIN_5
#define U12_PWM_PIN_GPIO_Port GPIOE
#define U12_in2_Pin GPIO_PIN_6
#define U12_in2_GPIO_Port GPIOE
#define U13_encoder_B_Pin GPIO_PIN_0
#define U13_encoder_B_GPIO_Port GPIOA
#define U13_encoder_A_Pin GPIO_PIN_1
#define U13_encoder_A_GPIO_Port GPIOA
#define U14_in2_Pin GPIO_PIN_8
#define U14_in2_GPIO_Port GPIOE
#define U14_PWM_PIN_Pin GPIO_PIN_9
#define U14_PWM_PIN_GPIO_Port GPIOE
#define U14_in1_Pin GPIO_PIN_11
#define U14_in1_GPIO_Port GPIOE
#define U15_in1_Pin GPIO_PIN_12
#define U15_in1_GPIO_Port GPIOE
#define U15_PWM_PIN_Pin GPIO_PIN_13
#define U15_PWM_PIN_GPIO_Port GPIOE
#define U15_in2_Pin GPIO_PIN_14
#define U15_in2_GPIO_Port GPIOE
#define U13_in1_Pin GPIO_PIN_15
#define U13_in1_GPIO_Port GPIOE
#define U13_PWM_PIN_Pin GPIO_PIN_14
#define U13_PWM_PIN_GPIO_Port GPIOB
#define U13_in2_Pin GPIO_PIN_15
#define U13_in2_GPIO_Port GPIOB
#define U12_encoder_B_Pin GPIO_PIN_12
#define U12_encoder_B_GPIO_Port GPIOD
#define U12_encoder_A_Pin GPIO_PIN_13
#define U12_encoder_A_GPIO_Port GPIOD
#define U14_encoder_A_Pin GPIO_PIN_15
#define U14_encoder_A_GPIO_Port GPIOA
#define LED_Pin GPIO_PIN_15
#define LED_GPIO_Port GPIOG
#define U14_encoder_B_Pin GPIO_PIN_3
#define U14_encoder_B_GPIO_Port GPIOB
#define U15_encoder_A_Pin GPIO_PIN_4
#define U15_encoder_A_GPIO_Port GPIOB
#define U15_encoder_B_Pin GPIO_PIN_5
#define U15_encoder_B_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
extern I2C_HandleTypeDef hi2c3;
extern UART_HandleTypeDef huart1;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
