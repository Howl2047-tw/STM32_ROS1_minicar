/* tasks.h */
#ifndef ROBOT_TASKS_H_
#define ROBOT_TASKS_H_

#include "main.h"
#include "cmsis_os.h"
#include "protocol.h"

// --- 機器人物理參數 ---
#define WHEEL_RADIUS    0.04f   // 輪子半徑 (米)
#define ROBOT_LX        0.10f   // 輪子距離中心 X 軸距離 (米)
#define ROBOT_LY        0.15f   // 輪子距離中心 Y 軸距離 (米)
#define ENCODER_CPR     3960.0f // 編碼器一圈的總計數 (Ticks)

// --- RTOS 物件 Handle ---
extern osMutexId_t cmdVelMutexHandle;
extern osMutexId_t odomMutexHandle;
extern osSemaphoreId_t imuDataReadySemHandle;

// --- 全域共享數據 (供協議層與任務層交換資訊) ---
extern RobotOdom current_odom;       // 由 Task_Odom 更新，Task_SerialCom 讀取發送
extern RobotVelocity target_velocity; // 由 Task_SerialCom 更新，Task_Motor 讀取控制

// --- 任務函式 ---
void Robot_Init_RTOS_Objects(void);
void Task_SerialCom(void *argument);
void Task_IMU(void *argument);
void Task_Motor(void *argument);
void Task_Odom(void *argument);

// --- 中斷呼叫介面 ---
void Robot_SignalImuReady_ISR(void);

#endif /* ROBOT_TASKS_H_ */
