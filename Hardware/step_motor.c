#include "step_motor.h"
#include "tim.h"
#include "delay.h"
#include "stdlib.h"

/*****************通道对应****************/
/*****************************************
		步进电机脉冲采用TIM1输出PWM控制
		TIM_CHANNEL_1 -> PA8
		方向控制 -> PA9
		使能控制 -> PA10
*****************************************/

extern uint8_t limit_flag;
extern volatile FlipState flip_state;
/**********************************步进电机定时器初始化********************************************/

/* 步进电机定时器TIM1初始化*/
void STEP_PWM_MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 23-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 100-1;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */
	//启动输出
//	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**********************************************************************************************/
/***************************************控制部分************************************************/
// 私有全局变量
static int32_t remaining_steps = 0;  // 剩余脉冲计数
static int8_t current_direction = 1; // 当前方向（1:正转/-1:反转）


// 电机使能
void Step_enable(void)			
{
	STEP_EN_H;
}

// 电机失能
void Step_disable(void)			
{
	STEP_EN_L;
}

// 步进电机初始化
void Stepper_Init(void) 
{		
		HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);  				// 启动PWM但不立即输出
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);	// 初始占空比0%
		Step_disable();  																	// 初始状态失能
}

// 设置方向（动态更新方向标志）
void Step_SetDirection(int8_t dir)			// 电机1改变方向
{
	current_direction = (dir > 0) ? 1 : -1;
	if(current_direction == 1)
	{
		STEP_DIR_H;
	}																// 正转
	else if(current_direction == -1)
	{
		STEP_DIR_L;
	}																// 反转
}

//// 步进电机启动（给50就可）
//void Step_pwm_Set(uint8_t motor1_n)
//{
////   HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
//	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, motor1_n);
////   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
//}

// 旋转指定角度（带方向控制）
void Stepper_Rotate(int32_t angle_deg, uint16_t rpm) {
	
		//使能
		Step_enable();
		// 计算所需脉冲数（128细分，200步/圈）
    int32_t steps = (angle_deg * 128 * 200) / 360;
    remaining_steps = abs(steps);
    
    // 设置方向
    Step_SetDirection((steps > 0) ? 1 : -1);
    
    // 计算PWM频率（RPM转Hz）
    uint32_t pulse_hz = (rpm * 128 * 200) / 60;
    __HAL_TIM_SET_PRESCALER(&htim1, (72000000 / (pulse_hz * 100)) - 1);
    
    // 启动电机和中断
    Step_enable();
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 50);  // 50%占空比
    HAL_TIM_PWM_Start_IT(&htim1, TIM_CHANNEL_1);  // 启动中断计数
}


// PWM脉冲完成中断回调
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == htim1.Instance)	// 确认是否为步进电机脉冲中断的回调
	{
		 if (remaining_steps > 0) {
            remaining_steps--;
     } 
		 else {
            HAL_TIM_PWM_Stop_IT(&htim1, TIM_CHANNEL_1);  // 停止输出
            Step_disable();  // 可选：自动失能
		 }
	}

}

// 急停处理
void Stepper_EmergencyStop(void) {
    HAL_TIM_PWM_Stop_IT(&htim1, TIM_CHANNEL_1);
    remaining_steps = 0;
    Step_disable();
}
