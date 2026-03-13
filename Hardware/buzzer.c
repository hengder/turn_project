#include "buzzer.h"
#include "delay.h"
#include "stm32f1xx_hal.h"

/*****************蜂鸣器*****************/

// 静态全局变量
static BuzzerMode current_mode = BUZZER_OFF;
//static uint32_t last_tick = 0;
//static uint8_t emergency_phase = 0;


// 初始化
void Buzzer_Init(void)
{
//		 MX_GPIO_Init();
}


// 设置蜂鸣器模式
void Buzzer_SetMode(BuzzerMode mode) 
{
    current_mode = mode;
    
    // 立即响应单次提示
    if (mode == BUZZER_SHORT_BEEP) {
				BUZZER_L;
        Delay_ms(100);  // 阻塞延时100ms
        BUZZER_H;
        current_mode = BUZZER_OFF;  // 自动结束
    }
}

// 更新蜂鸣器状态（非阻塞式）
void Buzzer_Update(void) 
{
    switch (current_mode) {
        case BUZZER_EMERGENCY:
            // 急促模式：300ms ON, 200ms OFF
						BUZZER_L;
						Delay_ms(250);
						BUZZER_H;
						Delay_ms(150);
            break;


        case BUZZER_SHORT_BEEP:
            // 单次提示：100ms后自动关闭
								Delay_ms(100);
                HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
                current_mode = BUZZER_OFF;
            break;

        default:
            // 保持静音
						BUZZER_H;
            break;
    }
}
