#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#include "motor_driver.h" // 借用 Wheel_t 定義

void Encoder_Init(void);
int16_t Encoder_Read(Wheel_t wheel);

#endif /* INC_ENCODER_H_ */
