#ifndef __STEP_MOTOR_H
#define __STEP_MOTOR_H

#include "main.h"

//端口定义
#define STEP_PUL_Pin GPIO_PIN_8
#define STEP_PUL_GPIO_Port GPIOA

#define STEP_DIR_Pin GPIO_PIN_9
#define STEP_DIR_GPIO_Port GPIOA

#define STEP_EN_Pin GPIO_PIN_10
#define STEP_EN_GPIO_Port GPIOA

// 方向定义
#define STEP_DIR_CW  1   // 顺时针（对应电机2为下层）
#define STEP_DIR_CCW -1  // 逆时针（对应电机3为下层）

// 定义步进电机参数
#define STEPS_PER_REV 200      // 步进电机每转步数（1.8度/步）
#define MICROSTEPS 64          // 驱动器细分
#define STEPS_FOR_90_DEGREES ((STEPS_PER_REV * MICROSTEPS) / 4)  // 90度需要的步数


//功能宏定义
#define STEP_EN_L HAL_GPIO_WritePin(STEP_EN_GPIO_Port, STEP_EN_Pin, GPIO_PIN_RESET)		//EN方向引脚，低电平
#define STEP_EN_H HAL_GPIO_WritePin(STEP_EN_GPIO_Port, STEP_EN_Pin, GPIO_PIN_SET)			//EN方向引脚，高电平

#define STEP_DIR_L HAL_GPIO_WritePin(STEP_DIR_GPIO_Port, STEP_DIR_Pin, GPIO_PIN_RESET)		//DIR方向引脚，低电平
#define STEP_DIR_H HAL_GPIO_WritePin(STEP_DIR_GPIO_Port, STEP_DIR_Pin, GPIO_PIN_SET)			//DIR方向引脚，高电平

//#define STEP_PUL_L HAL_GPIO_WritePin(STEP_PUL_GPIO_Port, STEP_PUL_Pin, GPIO_PIN_RESET)		//STEP脉冲引脚，低电平
//#define STEP_PUL_H HAL_GPIO_WritePin(STEP_PUL_GPIO_Port, STEP_PUL_Pin, GPIO_PIN_SET)			//STEP脉冲引脚，高电平


/***************************************函数封装************************************************/
// 初始化函数
void STEP_PWM_MX_TIM1_Init(void);
void Stepper_Init(void);

// 运动控制
void Stepper_Rotate(int32_t angle_deg, uint16_t rpm);
void Stepper_EmergencyStop(void);

// 使能及方向控制
void Step_enable(void);
void Step_disable(void);
void Step_SetDirection(int8_t dir);
#endif
