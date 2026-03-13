#ifndef __KEY_H
#define __KEY_H

#include "main.h"

//端口定义
#define KEY1_Pin GPIO_PIN_0
#define KEY1_GPIO_Port GPIOA
#define KEY2_Pin GPIO_PIN_1
#define KEY2_GPIO_Port GPIOA
//#define KEY3_Pin GPIO_PIN_2
//#define KEY3_GPIO_Port GPIOA
#define KEY3_Pin GPIO_PIN_2
#define KEY3_GPIO_Port GPIOA
#define KEY3_EXTI_IRQn EXTI2_IRQn

//功能宏定义


//函数封装
void Key_Init(void);
uint8_t Key_GetNum(void);

#endif
