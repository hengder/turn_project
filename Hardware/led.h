#ifndef __LED_H
#define __LED_H

#include "main.h"

//端口定义
#define LED_TEST_Pin GPIO_PIN_13
#define LED_TEST_GPIO_Port GPIOC

#define LED_WARN_Pin GPIO_PIN_12
#define LED_WARN_GPIO_Port GPIOB
#define LED_FLIP_Pin GPIO_PIN_13
#define LED_FLIP_GPIO_Port GPIOB
#define LED_FEED_Pin GPIO_PIN_14
#define LED_FEED_GPIO_Port GPIOB

//功能宏定义
#define LED_TEST_L HAL_GPIO_WritePin(LED_TEST_GPIO_Port, LED_TEST_Pin, GPIO_PIN_RESET)		//输送指示灯高电平
#define LED_TEST_H HAL_GPIO_WritePin(LED_TEST_GPIO_Port, LED_TEST_Pin, GPIO_PIN_SET)			//输送指示灯低电平

#define LED_FEED_L HAL_GPIO_WritePin(LED_FEED_GPIO_Port, LED_FEED_Pin, GPIO_PIN_RESET)		//输送指示灯高电平
#define LED_FEED_H HAL_GPIO_WritePin(LED_FEED_GPIO_Port, LED_FEED_Pin, GPIO_PIN_SET)			//输送指示灯低电平

#define LED_FLIP_L HAL_GPIO_WritePin(LED_FLIP_GPIO_Port, LED_FLIP_Pin, GPIO_PIN_RESET)		//翻转指示灯高电平
#define LED_FLIP_H HAL_GPIO_WritePin(LED_FLIP_GPIO_Port, LED_FLIP_Pin, GPIO_PIN_SET)			//翻转指示灯低电平

#define LED_WARN_L HAL_GPIO_WritePin(LED_WARN_GPIO_Port, LED_WARN_Pin, GPIO_PIN_RESET)		//输送指示灯高电平
#define LED_WARN_H HAL_GPIO_WritePin(LED_WARN_GPIO_Port, LED_WARN_Pin, GPIO_PIN_SET)			//输送指示灯低电平

//函数封装
void LED_Init(void);

#endif
