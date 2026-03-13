#ifndef __ENUM_H
#define __ENUM_H

#include "main.h"

// 系统状态定义
typedef enum {
    SYS_IDLE,           // 空闲状态（等待开始）
    SYS_FEEDING,        // 进料阶段（电机1正转）
		SYS_LOADING,				// 装载阶段
		SYS_FLIPPING,				//翻转阶段
		SYS_UNLOADING,			//返料阶段
} SystemState;

// 翻转部分传送带定义
typedef enum {
    LOWER_MOTOR2,  // 下层为电机2，上层为电机3
    LOWER_MOTOR3   // 下层为电机3，上层为电机2
} LowerMotorState;

//翻转方向定义
typedef enum {
    FLIP_DIR_CW,    // 顺时针翻转（下层→电机2）
    FLIP_DIR_CCW    // 逆时针翻转（下层→电机3）
} FlipDirection;

//翻转状态定义
typedef enum {
    FLIP_MOVING,    // 翻转运动中
    FLIP_STOPPED,   // 翻转完成停止
    FLIP_ERROR      // 错误状态
} FlipState;

#endif
