/* adxl345.c */
#include "adxl345.h"
#include <string.h> // for memset

// 內部緩衝區 (DMA 直接寫這裡)
static uint8_t imu_dma_buffer[6];
static volatile uint8_t data_ready_flag = 0;

uint8_t ADXL345_Init(I2C_HandleTypeDef *hi2c) {
    uint8_t wake_cmd = 0x08;
    if (HAL_I2C_Mem_Write(hi2c, ADXL345_ADDR, ADXL345_REG_POWER_CTL, 1, &wake_cmd, 1, 100) != HAL_OK) return 0;

    uint8_t format_cmd = 0x0B; // Full resolution, +/- 16g
    if (HAL_I2C_Mem_Write(hi2c, ADXL345_ADDR, ADXL345_REG_DATA_FMT, 1, &format_cmd, 1, 100) != HAL_OK) return 0;

    return 1; // Success
}

HAL_StatusTypeDef ADXL345_StartRead_DMA(I2C_HandleTypeDef *hi2c) {
    data_ready_flag = 0;
    memset(imu_dma_buffer, 0, 6);
    // 讀取 0x32 開始的 6 個 bytes
    return HAL_I2C_Mem_Read_DMA(hi2c, ADXL345_ADDR, ADXL345_REG_DATAX0, 1, imu_dma_buffer, 6);
}

// 給 Task 檢查用 (如果不用 Semaphore 的話)
uint8_t ADXL345_IsDataReady(void) {
    return data_ready_flag;
}

// 轉換 Raw Data
void ADXL345_GetData(ADXL345_Data_t *data) {
    // 保護：如果不 Ready 就不讀，或者讀舊值 (這裡假設 Caller 已確認 Ready)
    data->x = (int16_t)((imu_dma_buffer[1] << 8) | imu_dma_buffer[0]);
    data->y = (int16_t)((imu_dma_buffer[3] << 8) | imu_dma_buffer[2]);
    data->z = (int16_t)((imu_dma_buffer[5] << 8) | imu_dma_buffer[4]);

    data_ready_flag = 0; // 清除旗標
}

// 這是給 HAL Callback 呼叫的 Hook
void ADXL345_OnRxComplete(void) {
    data_ready_flag = 1;
}
