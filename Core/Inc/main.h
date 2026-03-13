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
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "delay.h"
#include "enum.h"

#include "led.h"
#include "step_motor.h"
#include "motor.h"
#include "key.h"
#include "oled.h"
#include "lightsensor.h"
#include "buzzer.h"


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
#define LED_TEST_Pin GPIO_PIN_13
#define LED_TEST_GPIO_Port GPIOC
#define Lightsensor2_Pin GPIO_PIN_14
#define Lightsensor2_GPIO_Port GPIOC
#define Lightsensor1_Pin GPIO_PIN_15
#define Lightsensor1_GPIO_Port GPIOC
#define KEY1_Pin GPIO_PIN_0
#define KEY1_GPIO_Port GPIOA
#define KEY2_Pin GPIO_PIN_1
#define KEY2_GPIO_Port GPIOA
#define KEY3_Pin GPIO_PIN_2
#define KEY3_GPIO_Port GPIOA
#define KEY3_EXTI_IRQn EXTI2_IRQn
#define BIN2_Pin GPIO_PIN_3
#define BIN2_GPIO_Port GPIOA
#define BIN1_Pin GPIO_PIN_4
#define BIN1_GPIO_Port GPIOA
#define AIN2_Pin GPIO_PIN_5
#define AIN2_GPIO_Port GPIOA
#define AIN1_Pin GPIO_PIN_6
#define AIN1_GPIO_Port GPIOA
#define PWMB_Pin GPIO_PIN_7
#define PWMB_GPIO_Port GPIOA
#define PWMA_Pin GPIO_PIN_0
#define PWMA_GPIO_Port GPIOB
#define PWMC_Pin GPIO_PIN_1
#define PWMC_GPIO_Port GPIOB
#define CIN1_Pin GPIO_PIN_10
#define CIN1_GPIO_Port GPIOB
#define CIN2_Pin GPIO_PIN_11
#define CIN2_GPIO_Port GPIOB
#define LED_WARN_Pin GPIO_PIN_12
#define LED_WARN_GPIO_Port GPIOB
#define LED_FLIP_Pin GPIO_PIN_13
#define LED_FLIP_GPIO_Port GPIOB
#define LED_FEED_Pin GPIO_PIN_14
#define LED_FEED_GPIO_Port GPIOB
#define BUZZER_Pin GPIO_PIN_15
#define BUZZER_GPIO_Port GPIOB
#define STEP_PUL_Pin GPIO_PIN_8
#define STEP_PUL_GPIO_Port GPIOA
#define STEP_DIR_Pin GPIO_PIN_9
#define STEP_DIR_GPIO_Port GPIOA
#define STEP_EN_Pin GPIO_PIN_10
#define STEP_EN_GPIO_Port GPIOA
#define Limt_F_Pin GPIO_PIN_15
#define Limt_F_GPIO_Port GPIOA
#define Limt_F_EXTI_IRQn EXTI15_10_IRQn
#define Limt_C_Pin GPIO_PIN_3
#define Limt_C_GPIO_Port GPIOB
#define Limt_C_EXTI_IRQn EXTI3_IRQn
#define Lightsensor3_Pin GPIO_PIN_4
#define Lightsensor3_GPIO_Port GPIOB
#define Lightsensor4_Pin GPIO_PIN_5
#define Lightsensor4_GPIO_Port GPIOB
#define OLED_SCL_Pin GPIO_PIN_8
#define OLED_SCL_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_9
#define OLED_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
