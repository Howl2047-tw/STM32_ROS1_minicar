/* tasks.c */
#include "tasks.h"
#include "protocol.h"
#include "motor_driver.h"
#include "encoder.h"
#include "adxl345.h"
#include <string.h>
#include <math.h>

// --- 全域變數定義 ---
osMutexId_t cmdVelMutexHandle;
osMutexId_t odomMutexHandle;
osSemaphoreId_t imuDataReadySemHandle;

RobotOdom current_odom;
RobotVelocity target_velocity;
static ADXL345_Data_t last_imu_raw;

extern UART_HandleTypeDef huart1;
extern I2C_HandleTypeDef hi2c3;

// ====================================================
// 協定層介面實作 (依據 protocol.c 的要求)
// ====================================================

/**
 * @brief 接收到完整訊息後的回調處理：STM32 作為 Slave 回應 Master (上位機)
 */
void Protocol_HandleMessage(MessageID id, uint8_t *payload, uint8_t len) {
    switch (id) {
        case ID_GET_VERSION:
            Protocol_SendPacket(ID_GET_VERSION, (uint8_t *)&firmware, sizeof(firmware));
            break;

        case ID_GET_ODOM:
            if (osMutexAcquire(odomMutexHandle, 10) == osOK) {
                Protocol_SendPacket(ID_GET_ODOM, (uint8_t *)&current_odom, sizeof(current_odom));
                osMutexRelease(odomMutexHandle);
            }
            break;

        case ID_SET_VELOCITY:
            if (len == sizeof(RobotVelocity)) {
                if (osMutexAcquire(cmdVelMutexHandle, 10) == osOK) {
                    memcpy(&target_velocity, payload, sizeof(RobotVelocity));
                    osMutexRelease(cmdVelMutexHandle);
                }
            }
            break;

        case ID_INIT_ODOM:
            if (osMutexAcquire(odomMutexHandle, 10) == osOK) {
                memset(&current_odom, 0, sizeof(current_odom));
                // 這裡可額外加入座標重置邏輯
                osMutexRelease(odomMutexHandle);
            }
            break;

        case ID_GET_IMU_DATA: {
            // 上位機 Data_holder 預期 9 個 float (ax,ay,az,gx,gy,gz,mx,my,mz)
            float imu_payload[9] = {0};
            const float scale = 0.0039f * 9.81f; // ADXL345 scale to m/s^2
            imu_payload[0] = last_imu_raw.x * scale;
            imu_payload[1] = last_imu_raw.y * scale;
            imu_payload[2] = last_imu_raw.z * scale;
            Protocol_SendPacket(ID_GET_IMU_DATA, (uint8_t *)imu_payload, sizeof(imu_payload));
            break;
        }

        default:
            break;
    }
}

/**
 * @brief 實作 protocol.c 中發送數據包到底層 UART 的介面
 */
void UART_Transmit(uint8_t *pData, uint16_t Size) {
    // 考慮通訊穩定性，此處建議使用阻塞模式或確保 DMA 已完成
    HAL_UART_Transmit(&huart1, pData, Size, 100);
}

// ====================================================
// 初始化與任務實作
// ====================================================

void Robot_Init_RTOS_Objects(void) {
    const osMutexAttr_t mutex_attr = { "mutex", osMutexPrioInherit, NULL, 0 };
    cmdVelMutexHandle = osMutexNew(&mutex_attr);
    odomMutexHandle = osMutexNew(&mutex_attr);

    const osSemaphoreAttr_t sem_attr = { "imuSem", 0, NULL, 0 };
    imuDataReadySemHandle = osSemaphoreNew(1, 0, &sem_attr);

    memset(&current_odom, 0, sizeof(current_odom));
    memset(&target_velocity, 0, sizeof(target_velocity));
}

void Robot_SignalImuReady_ISR(void) {
    osSemaphoreRelease(imuDataReadySemHandle);
}

/**
 * @brief 通訊任務：核心解析循環 (取代 Task_MicroROS)
 */
void Task_SerialCom(void *argument) {
    uint8_t rx_byte;
    Protocol_Init();

    for (;;) {
        // 從串口讀取位元組並餵入狀態機
        if (HAL_UART_Receive(&huart1, &rx_byte, 1, 10) == HAL_OK) {
            Protocol_ParseByte(rx_byte);
        } else {
            osDelay(1); // 避免無數據時空轉
        }
    }
}

/**
 * @brief IMU 數據讀取任務
 */
void Task_IMU(void *argument) {
    ADXL345_Init(&hi2c3);
    const uint32_t PERIOD = 20;
    uint32_t tick = osKernelGetTickCount();

    for (;;) {
        tick += PERIOD;
        ADXL345_StartRead_DMA(&hi2c3);
        if (osSemaphoreAcquire(imuDataReadySemHandle, 10) == osOK) {
            ADXL345_GetData(&last_imu_raw);
        }
        osDelayUntil(tick);
    }
}

/**
 * @brief 馬達控制任務：執行運動學逆解
 */
void Task_Motor(void *argument) {
    Motor_Init();
    RobotVelocity cmd;

    for (;;) {
        if (osMutexAcquire(cmdVelMutexHandle, 10) == osOK) {
            cmd = target_velocity;
            osMutexRelease(cmdVelMutexHandle);
        }

        // 單位轉換：上位機 cm/s -> 底層 m/s
        float vx = cmd.v_liner_x / 100.0f;
        float vy = -cmd.v_liner_y / 100.0f;   // 依照驅動邏輯鏡像修正
        float wz = -cmd.v_angular_z / 100.0f; // 0.01rad/s -> rad/s

        // 麥克納姆輪逆解
        float v_fl = vx - vy - wz * (ROBOT_LX + ROBOT_LY);
        float v_fr = vx + vy + wz * (ROBOT_LX + ROBOT_LY);
        float v_rl = vx + vy - wz * (ROBOT_LX + ROBOT_LY);
        float v_rr = vx - vy + wz * (ROBOT_LX + ROBOT_LY);

        // PWM 比例計算並設定
        Motor_SetSpeed(WHEEL_FL, (int16_t)(v_fl * 1000.0f));
        Motor_SetSpeed(WHEEL_FR, (int16_t)(v_fr * 1000.0f));
        Motor_SetSpeed(WHEEL_RL, (int16_t)(v_rl * 1000.0f));
        Motor_SetSpeed(WHEEL_RR, (int16_t)(v_rr * 1000.0f));

        osDelay(20);
    }
}

/**
 * @brief 里程計任務：執行運動學正解並積分位置
 */
void Task_Odom(void *argument) {
    Encoder_Init();
    uint32_t last_time = HAL_GetTick();
    double pos_x = 0, pos_y = 0, pos_yaw = 0;

    for (;;) {
        uint32_t now = HAL_GetTick();
        double dt = (now - last_time) / 1000.0;
        if (dt <= 0) dt = 0.1;
        last_time = now;

        int16_t c_fl = Encoder_Read(WHEEL_FL);
        int16_t c_fr = Encoder_Read(WHEEL_FR);
        int16_t c_rl = Encoder_Read(WHEEL_RL);
        int16_t c_rr = Encoder_Read(WHEEL_RR);

        double d_scale = (2 * M_PI * WHEEL_RADIUS) / ENCODER_CPR;
        double d_fl = c_fl * d_scale;
        double d_fr = c_fr * d_scale;
        double d_rl = c_rl * d_scale;
        double d_rr = c_rr * d_scale;

        // 麥克納姆輪正解 (輪速轉為機器人速度)
        double vx = (d_fl + d_fr + d_rl + d_rr) / 4.0 / dt;
        double vy = (d_fl - d_fr - d_rl + d_rr) / 4.0 / dt;
        double wz = (d_fl - d_fr + d_rl - d_rr) / (4.0 * (ROBOT_LX + ROBOT_LY)) / dt;

        // 物理位置積分
        pos_yaw += wz * dt;
        pos_x += (vx * cos(pos_yaw) - vy * sin(pos_yaw)) * dt;
        pos_y += (vx * sin(pos_yaw) + vy * cos(pos_yaw)) * dt;

        // 更新全域數據結構以供協議回傳 (單位需與上位機對齊)
        if (osMutexAcquire(odomMutexHandle, 10) == osOK) {
            current_odom.v_liner_x = (int16_t)(vx * 100);
            current_odom.v_liner_y = (int16_t)(vy * 100);
            current_odom.v_angular_z = (int16_t)(wz * 100);
            current_odom.x = (int32_t)(pos_x * 100);
            current_odom.y = (int32_t)(pos_y * 100);
            current_odom.yaw = (int16_t)(pos_yaw * 100);
            osMutexRelease(odomMutexHandle);
        }

        osDelay(100); // 10Hz 更新頻率即可
    }
}
