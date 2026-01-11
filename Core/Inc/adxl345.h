/* adxl345.h */
#ifndef INC_ADXL345_H_
#define INC_ADXL345_H_

#include "main.h"

// ... (保留原本的定義) ...
#define ADXL345_ADDR          (0x53 << 1)
#define ADXL345_REG_DEVID     0x00
#define ADXL345_REG_POWER_CTL 0x2D
#define ADXL345_REG_DATA_FMT  0x31
#define ADXL345_REG_DATAX0    0x32
#define ADXL345_DEVICE_ID     0xE5

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} ADXL345_Data_t;

// 初始化 (保留原本的 Blocking 方式，因為初始化只做一次，沒必要用 DMA)
uint8_t ADXL345_Init(I2C_HandleTypeDef *hi2c);

// [新增] 啟動 DMA 讀取請求
HAL_StatusTypeDef ADXL345_StartRead_DMA(I2C_HandleTypeDef *hi2c);

// [新增] 檢查數據是否準備好 (1: Ready, 0: Not Ready)
uint8_t ADXL345_IsDataReady(void);

// [新增] 取得處理好的數據 (並清除 Ready 旗標)
void ADXL345_GetData(ADXL345_Data_t *data);

void ADXL345_OnRxComplete(void);

#endif /* INC_ADXL345_H_ */
