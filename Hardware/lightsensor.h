#ifndef __LIGHT_SENSOR_H
#define __LIGHT_SENSOR_H

#include "main.h"

//端口定义
#define Lightsensor1_Pin GPIO_PIN_15
#define Lightsensor1_GPIO_Port GPIOC

#define Lightsensor2_Pin GPIO_PIN_14
#define Lightsensor2_GPIO_Port GPIOC

#define Lightsensor3_Pin GPIO_PIN_4
#define Lightsensor3_GPIO_Port GPIOB

#define Lightsensor4_Pin GPIO_PIN_5
#define Lightsensor4_GPIO_Port GPIOB

//#define Limt_F_Pin GPIO_PIN_15
//#define Limt_F_GPIO_Port GPIOA
//#define Limt_F_EXTI_IRQn EXTI15_10_IRQn
//#define Limt_C_Pin GPIO_PIN_3
//#define Limt_C_GPIO_Port GPIOB
//#define Limt_C_EXTI_IRQn EXTI3_IRQn
//功能宏定义


//函数封装

void LightSensor_Init(void);
uint8_t LightSensor1_Get(void);
uint8_t LightSensor2_Get(void);
uint8_t LightSensor3_Get(void);
uint8_t LightSensor4_Get(void);

//uint8_t Limit_C(void);
//uint8_t Limit_F(void);
#endif
