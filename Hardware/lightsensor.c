#include "lightsensor.h"
#include "gpio.h"

void LightSensor_Init(void)
{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
//	
//	GPIO_InitTypeDef GPIO_InitStructure;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	MX_GPIO_Init();
}


//放料
uint8_t LightSensor1_Get(void)
{
	return HAL_GPIO_ReadPin(Lightsensor1_GPIO_Port, Lightsensor1_Pin);
}
//进入
uint8_t LightSensor2_Get(void)
{
	return HAL_GPIO_ReadPin(Lightsensor2_GPIO_Port, Lightsensor2_Pin);
}

//传送2到位
uint8_t LightSensor3_Get(void)
{
	return HAL_GPIO_ReadPin(Lightsensor3_GPIO_Port, Lightsensor3_Pin);
}

//传送4到位
uint8_t LightSensor4_Get(void)
{
	return HAL_GPIO_ReadPin(Lightsensor4_GPIO_Port, Lightsensor4_Pin);
}

////限位close
//uint8_t Limit_C(void)
//{
//	return HAL_GPIO_ReadPin(Limt_C_GPIO_Port, Limt_C_Pin);
//}

////限位far
//uint8_t Limit_F(void)
//{
//	return HAL_GPIO_ReadPin(Limt_F_GPIO_Port, Limt_F_Pin);
//}
