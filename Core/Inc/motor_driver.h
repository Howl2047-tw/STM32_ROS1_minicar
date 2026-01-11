#ifndef INC_MOTOR_DRIVER_H_
#define INC_MOTOR_DRIVER_H_

#include "main.h"

// 定義輪子名稱
typedef enum {
    WHEEL_FL = 0, // 左前 (U13)
    WHEEL_FR,     // 右前 (U14)
    WHEEL_RL,     // 左後 (U12)
    WHEEL_RR      // 右後 (U15)
} Wheel_t;

// 初始化馬達 PWM
void Motor_Init(void);

// 設定速度 (-1000 ~ 1000)
void Motor_SetSpeed(Wheel_t wheel, int16_t speed);

#endif /* INC_MOTOR_DRIVER_H_ */
