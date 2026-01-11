#include "motor_driver.h"
#include "tim.h"
#include "gpio.h"

// 引用外部定義的 Timer Handles
extern TIM_HandleTypeDef htim1;  // U14(FR), U15(RR)
extern TIM_HandleTypeDef htim9;  // U12(RL)
extern TIM_HandleTypeDef htim12; // U13(FL)

void Motor_Init(void) {
    // 啟動 PWM 通道
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);  // U14 PWM
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);  // U15 PWM
    HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_1);  // U12 PWM
    HAL_TIM_PWM_Start(&htim12, TIM_CHANNEL_1); // U13 PWM (注意: tim.c 顯示 TIM12 是 Channel 1)
}

void Motor_SetSpeed(Wheel_t wheel, int16_t speed) {
    // 限制 PWM 範圍
    int32_t pulse = (int32_t)speed * 65535 / 1000;

    if (pulse > 65535) pulse = 65535;
    if (pulse < -65535) pulse = -65535;

    GPIO_TypeDef *pPort1, *pPort2;
    uint16_t pPin1, pPin2;
    TIM_HandleTypeDef *htim;
    uint32_t channel;

    // 取絕對值給 PWM 暫存器用
    int16_t abs_pulse = (pulse > 0) ? pulse : -pulse;

    // 根據你的 U編號分配
    switch(wheel) {
        case WHEEL_FL: // U13 (左前)
            pPort1 = U13_in1_GPIO_Port; pPin1 = U13_in1_Pin;
            pPort2 = U13_in2_GPIO_Port; pPin2 = U13_in2_Pin;
            htim = &htim12; channel = TIM_CHANNEL_1;
            break;

        case WHEEL_FR: // U14 (右前)
            pPort1 = U14_in1_GPIO_Port; pPin1 = U14_in1_Pin;
            pPort2 = U14_in2_GPIO_Port; pPin2 = U14_in2_Pin;
            htim = &htim1; channel = TIM_CHANNEL_1;
            break;

        case WHEEL_RL: // U12 (左後)
            pPort1 = U12_in1_GPIO_Port; pPin1 = U12_in1_Pin;
            pPort2 = U12_in2_GPIO_Port; pPin2 = U12_in2_Pin;
            htim = &htim9; channel = TIM_CHANNEL_1;
            break;

        case WHEEL_RR: // U15 (右後)
            pPort1 = U15_in1_GPIO_Port; pPin1 = U15_in1_Pin;
            pPort2 = U15_in2_GPIO_Port; pPin2 = U15_in2_Pin;
            htim = &htim1; channel = TIM_CHANNEL_3;
            break;

        default: return;
    }

    // ============================================
    // 【修改重點】：處理左側馬達物理反轉
    // ============================================
    int32_t final_pulse = pulse;

    // 針對左前 (FL) 和 左後 (RL) 進行邏輯反轉
    if (wheel == WHEEL_FL || wheel == WHEEL_RL) {
        final_pulse = -pulse;
    }

    // ============================================
    // 【修改重點 2】：解決「前進變後退」的問題
    // 原本 >= 0 是 SET/RESET，現在改成 RESET/SET
    // 這會把整台車的前後方向完全翻轉過來
    // ============================================
    if (final_pulse >= 0) {
    	//原本是 SET/RESET，現在改成 RESET/SET
        HAL_GPIO_WritePin(pPort1, pPin1, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(pPort2, pPin2, GPIO_PIN_SET);
    } else {
        //原本是 RESET/SET，現在改成 SET/RESET
        HAL_GPIO_WritePin(pPort1, pPin1, GPIO_PIN_SET);
        HAL_GPIO_WritePin(pPort2, pPin2, GPIO_PIN_RESET);
    }

    // 設定 PWM (PWM 佔空比永遠是正的)
    __HAL_TIM_SET_COMPARE(htim, channel, abs_pulse);
}
