#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#include <stdint.h>

/* 協議常數定義 */
#define FIX_HEAD 0x5A          // 幀頭
#define MSG_BUF_SIZE 255       // 最大緩衝區

/* MESSAGE_ID 定義 */
typedef enum {
    ID_GET_VERSION = 0,
    ID_SET_ROBOT_PARAMTER = 1,
    ID_GET_ROBOT_PARAMTER = 2,
    ID_INIT_ODOM = 3,
    ID_SET_VELOCITY = 4,
    ID_GET_ODOM = 5,
    ID_GET_PID_DATA = 6,
    ID_GET_IMU_DATA = 7,
} MessageID;

/* 接收狀態機 */
typedef enum {
    STATE_RECV_FIX = 0,
    STATE_RECV_ID,
    STATE_RECV_LEN,
    STATE_RECV_DATA,
    STATE_RECV_CHECK
} RecvState;

#pragma pack(1) // 強制 1 位元組對齊，確保與上位機一致

/* 里程計數據結構 */
typedef struct {
    int16_t v_liner_x;     // 前向速度 cm/s
    int16_t v_liner_y;     // 橫向速度 cm/s (差分車為0)
    int16_t v_angular_z;   // 角速度 0.01 rad/s
    int32_t x;             // 座標 x (cm)
    int32_t y;             // 座標 y (cm)
    int16_t yaw;           // 航向角 0.01 rad
} RobotOdom;

/* 速度指令結構 */
typedef struct {
    int16_t v_liner_x;     // cm/s
    int16_t v_liner_y;     // cm/s
    int16_t v_angular_z;   // 0.01 rad/s
} RobotVelocity;

/* 韌體資訊 */
typedef struct {
    char version[16];
    char time[16];
} RobotFirmware;

#pragma pack()

/* 外部介面函數 */
void Protocol_Init(void);
void Protocol_ParseByte(uint8_t byte);
void Protocol_SendPacket(MessageID id, uint8_t *data, uint8_t len);

#endif
