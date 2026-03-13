/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "can.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
	/******************************枚举类型实例化*************************************/
//系统状态
SystemState sys_state = SYS_IDLE;						// 初始状态为空闲
////下层电机
//LowerMotorState lower_motor = LOWER_MOTOR2;  // 初始状态下层为电机2
//翻转方向
FlipDirection flip_dir = FLIP_DIR_CW; 			 // 初始为顺时针
//翻转状态
volatile FlipState flip_state = FLIP_STOPPED;	//翻转状态
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
//变量
uint8_t KeyNum = 0;
uint8_t emergency_stop = 0;
volatile uint8_t limit_flag = 0; 						 			// 限位触发标志
volatile uint8_t flip_position = 0; 							// 0:电机2在下层 1:电机3在下层
volatile BuzzerMode buzzer_mode = BUZZER_OFF;  		// 全局蜂鸣器状态
//uint32_t buzzer_tick = 0;                      	// 计时变量

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* 复位翻转机构到初始位置 */
void Reset_FlipMechanism(void) {
    if(flip_position == 1) 
		{ 
				// 只有当电机3在下层时才需要复位
        Stepper_Rotate(-1990, 25); //旋转1990度
				LED_FLIP_H;
				flip_state = FLIP_MOVING;
        while(flip_state != FLIP_STOPPED) {
            if(emergency_stop) {
                Stepper_EmergencyStop();
                break;
            }
            // 可以添加超时检测
        }
    }
    flip_position = 0; // 复位后电机2在下层
}

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_TIM1_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_CAN_Init();
  /* USER CODE BEGIN 2 */
	/******************************外设初始化*************************************/
	/****************************************************************************/
	LED_Init();								//led灯初始化
	Key_Init();								//按键初始化
	OLED_Init();							//屏幕初始化
	LightSensor_Init();				//光敏传感器初始化
	Buzzer_Init();						//蜂鸣器初始化
	Motor_Init();							//直流电机初始化
	STEP_PWM_MX_TIM1_Init();	//步进电机定时器初始化
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	HAL_TIM_Base_Start_IT(&htim4); //开启定时器1中断
	OLED_ShowStatus("IDLE", 0, 0, 0, 0);  // 初始状态显示
  while (1)
  {	
//		__DSB(); // 数据同步屏障，确保之前的内存操作完成
//    __ISB(); // 指令同步屏障，刷新指令流水线

		/********按键检测********/
		KeyNum = Key_GetNum();
		/*****蜂鸣器状态更新*****/
		Buzzer_Update();				
		/*****急停按钮（中断中）及处理*****/
		if (emergency_stop) {
			// 急停处理：关闭所有电机
						Motor_Stop(MOTOR1);
						Motor_Stop(MOTOR2);
						Motor_Stop(MOTOR3);
						Stepper_EmergencyStop();
						LED_FEED_L;
						LED_FLIP_L;
						LED_WARN_H;
						Buzzer_SetMode(BUZZER_EMERGENCY);
						OLED_ShowStatus("STOP", 0, 0, 0, 0);
						OLED_ShowString(4, 1, "EMERGENCY STOP!");

						// 检测恢复按钮
            if (KeyNum == 2) {
                emergency_stop = 0;  	// 清除急停标志
								Buzzer_SetMode(BUZZER_OFF);					// 关闭蜂鸣器
                sys_state = SYS_IDLE;
                OLED_ShowStatus("IDLE", 0, 0, 0, 0);  // 恢复初始状态显示
								LED_WARN_L;
            }
            continue;
        }	
		
//				/*****限位test*****/
//				else if(limit_flag == 1)
//				{
//						OLED_ShowStatus("IDLE", 1, 1, 1, 0);  // 显示测试信息
//						OLED_LimitStatus("F");
//						LED_TEST_L;
//						limit_flag = 0; // 处理完后清除标志
//				}
//				else if(limit_flag == 2)
//				{
//						OLED_ShowStatus("IDLE", 1, 2, 1, 0);  // 显示测试信息
//						OLED_LimitStatus("N");
//						LED_TEST_H;
//						limit_flag = 0; // 处理完后清除标志
//				}
				
		/*****主程序状态机*****/
		switch (sys_state) {
						/*---------------- 空闲状态 ----------------*/
            case SYS_IDLE: 	
                if (KeyNum == 1) {
										Motor_Forward(MOTOR1, 90);  // 进料电机启动
										sys_state = SYS_FEEDING;
										LED_FEED_H;
										OLED_ShowStatus("FEED", 1, 0, 0, 0);
                }
                break;
								
						/*---------------- 进料状态 ----------------*/
            case SYS_FEEDING:
                if (LightSensor2_Get() == 0) {
										Buzzer_SetMode(BUZZER_SHORT_BEEP);		//到位，响声
										if (flip_dir == FLIP_DIR_CW){
											Motor_Forward(MOTOR2, 90);  // 下层为电机2
											LED_FEED_H;
											OLED_ShowStatus("LOAD", 1, 1, 0, 0);
										} 
										else {
											Motor_Forward(MOTOR3, 90);  // 下层为电机3
											LED_FEED_H;
											OLED_ShowStatus("LOAD", 1, 0, 1, 0);
										}
										sys_state = SYS_LOADING;
                } 
                break;

						/*---------------- 装载状态 ----------------*/
						case SYS_LOADING:
							if ((flip_dir == FLIP_DIR_CW && LightSensor3_Get() == 0) || 
									(flip_dir == FLIP_DIR_CCW && LightSensor4_Get() == 0)) {
									Buzzer_SetMode(BUZZER_SHORT_BEEP);		//到位，响声
									Motor_Stop(MOTOR1);
									LED_FEED_L;
									if (flip_dir == FLIP_DIR_CW){
										Motor_Stop(MOTOR2);
										OLED_ShowStatus("FLIP", 0, 0, 0, 0);
										Delay_ms(5000);
										LED_FLIP_H;
										OLED_ShowStatus("FLIP", 0, 0, 0, 1);
									}
									else{
										Motor_Stop(MOTOR3);
										OLED_ShowStatus("FLIP", 0, 0, 0, 0);
										Delay_ms(5000);
										LED_FLIP_H;
										OLED_ShowStatus("FLIP", 0, 0, 0, -1);
									}
                
									sys_state = SYS_FLIPPING;
            }
            break;
								
						/*---------------- 翻转状态 ----------------*/
            case SYS_FLIPPING:
								Stepper_Rotate((flip_dir == FLIP_DIR_CW) ? 1990 : -1990, 25); // 方向动态切换
								Delay_s(15);
								LED_FLIP_L;
								// 启动返料
								Motor_Reverse(MOTOR1, 90);
								if (flip_dir == FLIP_DIR_CW) {
										Motor_Reverse(MOTOR3, 90);  // 翻转后下层为电机3
										LED_FEED_H;
										OLED_ShowStatus("ULOAD", -1, 0, -1, 0);
								} 
								else {
										Motor_Reverse(MOTOR2, 90);  // 翻转后下层为电机2
										LED_FEED_H;
										OLED_ShowStatus("ULOAD", -1, -1, 0, 0);
								}
								flip_dir = (flip_dir == FLIP_DIR_CW) ? FLIP_DIR_CCW : FLIP_DIR_CW; // 切换翻转方向
								sys_state = SYS_UNLOADING;
            break;

						/*---------------- 返料状态 ----------------*/
						case SYS_UNLOADING:
								if (LightSensor1_Get() == 0) {
										Buzzer_SetMode(BUZZER_SHORT_BEEP);		//到位，响声
//										Delay_ms(2500);		
										if (flip_dir == FLIP_DIR_CCW){
											Motor_Stop(MOTOR3);
											LED_FEED_L;
											Motor_Stop(MOTOR3);
											OLED_ShowStatus("IDLE", 0, 0, 0, 0);
										}
										else{
											Motor_Stop(MOTOR2);
											LED_FEED_L;
											Motor_Stop(MOTOR2);
											OLED_ShowStatus("IDLE", 0, 0, 0, 0);
										}
										Motor_Stop(MOTOR1);
										sys_state = SYS_IDLE;
										OLED_ShowString(4, 1, "COMPLETE!");
            }
            break;
        }
		 
		Delay_ms(10);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/*******************************中断处理*************************************/
//急停处理
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
		switch(GPIO_Pin){
		//急停处理
			case KEY3_Pin:				
						// 设置标志位（非关键操作延后处理）
						emergency_stop = 1;
//						buzzer_mode = BUZZER_EMERGENCY;  // 蜂鸣器进入紧急模式
						break;
			
//		//远端限位处理
//			case Limt_F_Pin:
//						limit_flag = 1;		// 设置远端限位标志
//						flip_position = 0;	//电机2在下层,停止翻转
//						if(flip_state == FLIP_MOVING) {
//						Stepper_EmergencyStop();
//						flip_state = FLIP_STOPPED;
//            }
//						break;
//			
//		//近端限位处理
//			case Limt_C_Pin:
//						limit_flag = 2;  // 设置近端限位标志
//						flip_position = 1;	//电机3在下层,停止翻转
//						if(flip_state == FLIP_MOVING) {
//                Stepper_EmergencyStop();
//                flip_state = FLIP_STOPPED;
//            }
//						break;
//			default:
//						break;
		}
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
