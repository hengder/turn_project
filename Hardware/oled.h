#ifndef __OLED_H
#define __OLED_H

#include "main.h"

//端口定义
#define OLED_SCL_Pin GPIO_PIN_8
#define OLED_SCL_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_9
#define OLED_SDA_GPIO_Port GPIOB


//函数封装
void OLED_Init(void);							//初始化
void OLED_Clear(void);						//清屏
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);														//显示字符，行、列、内容
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);				//显示数字，行、列、数字、长度
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);	//显示有符号数字，行、列、数字、长度
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);		
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

void OLED_ShowStatus(char* status, int8_t motor1_dir, int8_t motor2_dir, int8_t motor3_dir, int8_t step_motor1_dir);
void OLED_LimitStatus(char* limit_flag);

#endif
