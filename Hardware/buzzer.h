#ifndef __BUZZER_H
#define __BUZZER_H

#include "main.h"

//端口定义
#define BUZZER_Pin GPIO_PIN_15
#define BUZZER_GPIO_Port GPIOB

//功能宏定义
#define BUZZER_L HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET)		
#define BUZZER_H HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET)			

// 蜂鸣器模式定义
typedef enum {
    BUZZER_OFF,          // 静音
    BUZZER_EMERGENCY,    // 紧急模式（急促响声）
    BUZZER_SHORT_BEEP    // 单次短鸣
} BuzzerMode;



//函数封装
void Buzzer_Init(void);		// 初始化函数
void Buzzer_SetMode(BuzzerMode mode);		// 设置蜂鸣器模式
void Buzzer_Update(void);			// 处理蜂鸣器状态（需在主循环中周期性调用）

#endif
