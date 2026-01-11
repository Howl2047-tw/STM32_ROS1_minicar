#include "protocol.h"
#include <string.h>

/* 外部參考：需由 tasks.c 或 usart.c 實現 */
extern void Protocol_HandleMessage(MessageID id, uint8_t *payload, uint8_t len);
extern void UART_Transmit(uint8_t *pData, uint16_t Size);

/* 內部變數 */
static RecvState current_state = STATE_RECV_FIX;
static uint8_t rx_data[MSG_BUF_SIZE];
static uint8_t rx_idx = 0;
static uint8_t msg_id = 0;
static uint8_t msg_len = 0;
static uint8_t calc_checksum = 0;

/* 韌體資訊 (與 protocol.h 中的 RobotFirmware 結構一致) */
const RobotFirmware firmware = {"v1.0.0", "2026-01-11"};

/**
 * @brief 初始化協議狀態機
 */
void Protocol_Init(void) {
    current_state = STATE_RECV_FIX;
    rx_idx = 0;
    calc_checksum = 0;
}

/**
 * @brief 處理從 UART 接收到的每一個 Byte
 */
void Protocol_ParseByte(uint8_t c) {
    switch (current_state) {
        case STATE_RECV_FIX:
            if (c == FIX_HEAD) {
                calc_checksum = c;
                current_state = STATE_RECV_ID;
            }
            break;

        case STATE_RECV_ID:
            msg_id = c;
            calc_checksum += c;
            current_state = STATE_RECV_LEN;
            break;

        case STATE_RECV_LEN:
            msg_len = c;
            calc_checksum += c;
            rx_idx = 0;

            if (msg_len == 0) {
                current_state = STATE_RECV_CHECK;
            } else if (msg_len > MSG_BUF_SIZE) {
                // 超過緩衝區大小，視為無效幀，重置狀態機
                current_state = STATE_RECV_FIX;
            } else {
                current_state = STATE_RECV_DATA;
            }
            break;

        case STATE_RECV_DATA:
            rx_data[rx_idx++] = c;
            calc_checksum += c;
            if (rx_idx >= msg_len) {
                current_state = STATE_RECV_CHECK;
            }
            break;

        case STATE_RECV_CHECK:
            if (calc_checksum == c) {
                // 校驗成功，執行高層邏輯
                Protocol_HandleMessage((MessageID)msg_id, rx_data, msg_len);
            }
            current_state = STATE_RECV_FIX;
            break;

        default:
            current_state = STATE_RECV_FIX;
            break;
    }
}

/**
 * @brief 封裝並發送數據包到上位機
 */
void Protocol_SendPacket(MessageID id, uint8_t *data, uint8_t len) {
    uint8_t header[3];
    header[0] = FIX_HEAD;
    header[1] = (uint8_t)id;
    header[2] = len;

    uint8_t checksum = header[0] + header[1] + header[2];
    for (uint8_t i = 0; i < len; i++) {
        checksum += data[i];
    }

    /* 依序發送 幀頭(3 bytes) -> 數據(len bytes) -> 校驗(1 byte) */
    UART_Transmit(header, 3);
    if (len > 0 && data != NULL) {
        UART_Transmit(data, len);
    }
    UART_Transmit(&checksum, 1);
}
