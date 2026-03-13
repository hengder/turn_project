#include "motor.h"                  // Device header
#include "tim.h"

/*****************通道对应****************/
/*****************************************
		直流电机采用TIM3输出PWM控制
		TIM_CHANNEL_3 -> 电机3翻转传送A
		TIM_CHANNEL_2 -> 电机2翻转传送B
		TIM_CHANNEL_4 -> 电机1输送C
*****************************************/

void Motor_Init(void)
{
	//启动PWM输出
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);			//翻转传送A
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);			//翻转传送B
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);			//输送C
}

//电机正转（输入id、速度范围0-100）
void Motor_Forward(uint8_t motor_id, uint8_t speed) 
{
    switch (motor_id) {
        case MOTOR1:
            CIN1_H;
            CIN2_L;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, speed);
            break;
        // 类似处理MOTOR2和MOTOR3...
				case MOTOR2:
            AIN1_H;
            AIN2_L;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, speed);
            break;
				case MOTOR3:
						BIN1_H;
            BIN2_L;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, speed);
            break;
    }
}


//电机反转（输入id、速度范围0-100）
void Motor_Reverse(uint8_t motor_id, uint8_t speed) 
{
    switch (motor_id) {
        case MOTOR1:
            CIN1_L;
            CIN2_H;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, speed);
            break;
				case MOTOR2:
            AIN1_L;
            AIN2_H;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, speed);
            break;
				case MOTOR3:
            BIN1_L;
            BIN2_H;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, speed);
            break;
    }
}

//电机停止
void Motor_Stop(uint8_t motor_id) 
{
   switch (motor_id) {
        case MOTOR1:
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);  // 占空比为0，没输出
            break;
				case MOTOR2:
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
            break;
				case MOTOR3:
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
            break;
    }  
}
