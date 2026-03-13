#include "beep.h"
#include "delay.h"
#include "tim.h"

/*****************蜂鸣器初始化*****************/
/*****************************************
				急停时TIM1可用于蜂鸣器pwm生成
*****************************************/
void Beep_Init(void)
{

}

void Beep_warning(void)
{
		HAL_GPIO_TogglePin(BEEP_GPIO_Port,BEEP_Pin);//每隔500切换换一次蜂鸣器状态
		Delay_ms(200);
}
