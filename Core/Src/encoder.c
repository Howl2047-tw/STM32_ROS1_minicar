#include "encoder.h"
#include "tim.h"

// 引用外部 Timer Handles
extern TIM_HandleTypeDef htim2; // U14 Encoder (FR)
extern TIM_HandleTypeDef htim3; // U15 Encoder (RR)
extern TIM_HandleTypeDef htim4; // U12 Encoder (RL)
extern TIM_HandleTypeDef htim5; // U13 Encoder (FL)

void Encoder_Init(void) {
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim5, TIM_CHANNEL_ALL);
}

int16_t Encoder_Read(Wheel_t wheel) {
    TIM_HandleTypeDef *htim = NULL;
    int16_t count = 0;

    switch(wheel) {
        case WHEEL_FL: htim = &htim5; break;
        case WHEEL_FR: htim = &htim2; break;
        case WHEEL_RL: htim = &htim4; break;
        case WHEEL_RR: htim = &htim3; break;
        default: return 0;
    }

    if (htim != NULL) {
        count = (int16_t)__HAL_TIM_GET_COUNTER(htim);
        __HAL_TIM_SET_COUNTER(htim, 0);
    }

    // --- 修改重點：與 motor_driver.c 的邏輯保持鏡像一致 ---
    // 當機器人向前移動時，左側馬達受到的指令是反向的
    // 為了讓 Odom 計算時「前進 = 正數」，這裡必須把左側讀值取負號
    if (wheel == WHEEL_FL || wheel == WHEEL_RL) {
        return -count;
    }

    return count;
}
