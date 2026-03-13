#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"

// 电机编号定义
#define MOTOR1 1
#define MOTOR2 2
#define MOTOR3 3

//端口定义
#define AIN1_Pin GPIO_PIN_6
#define AIN1_GPIO_Port GPIOA
#define AIN2_Pin GPIO_PIN_5
#define AIN2_GPIO_Port GPIOA
#define PWMA_Pin GPIO_PIN_0
#define PWMA_GPIO_Port GPIOB

#define BIN1_Pin GPIO_PIN_4
#define BIN1_GPIO_Port GPIOA
#define BIN2_Pin GPIO_PIN_3
#define BIN2_GPIO_Port GPIOA
#define PWMB_Pin GPIO_PIN_7
#define PWMB_GPIO_Port GPIOA

#define CIN1_Pin GPIO_PIN_10
#define CIN1_GPIO_Port GPIOB
#define CIN2_Pin GPIO_PIN_11
#define CIN2_GPIO_Port GPIOB
#define PWMC_Pin GPIO_PIN_1
#define PWMC_GPIO_Port GPIOB

//功能宏定义
#define AIN1_L HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET)		//AIN1,高电平
#define AIN1_H HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET)			//AIN1，低电平
#define AIN2_L HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET)		//AIN2,高电平
#define AIN2_H HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET)			//AIN2，低电平

#define BIN1_L HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET)		//BIN1,高电平
#define BIN1_H HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET)			//BIN1，低电平
#define BIN2_L HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET)		//BIN2,高电平
#define BIN2_H HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET)			//BIN2，低电平

#define CIN1_L HAL_GPIO_WritePin(CIN1_GPIO_Port, CIN1_Pin, GPIO_PIN_RESET)		//BIN1,高电平
#define CIN1_H HAL_GPIO_WritePin(CIN1_GPIO_Port, CIN1_Pin, GPIO_PIN_SET)			//BIN1，低电平
#define CIN2_L HAL_GPIO_WritePin(CIN2_GPIO_Port, CIN2_Pin, GPIO_PIN_RESET)		//BIN2,高电平
#define CIN2_H HAL_GPIO_WritePin(CIN2_GPIO_Port, CIN2_Pin, GPIO_PIN_SET)			//BIN2，低电平

//函数封装
/*初始化*/
void Motor_Init(void);		//初始化

//TEST总体控制
void Motor_Forward(uint8_t motor_id, uint8_t speed);//电机正转
void Motor_Reverse(uint8_t motor_id, uint8_t speed);//电机反转
void Motor_Stop(uint8_t motor_id);									//电机停止
#endif
