/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications (Refactored for Serial Protocol)
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adxl345.h"
#include "motor_driver.h"
#include "encoder.h"
#include "protocol.h"   // 引入自定義協議
#include "tasks.h"      // 引入任務定義與數據結構
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

// 1. 通訊任務屬性：取代原本的 MicroROS 任務
// 優先級設為 High，確保能即時解析 UART 數據包
const osThreadAttr_t serialTask_attributes = {
  .name = "serialTask",
  .stack_size = 512 * 4, // 協議解析不需要 3000 這麼大，512 綽綽有餘
  .priority = (osPriority_t) osPriorityHigh,
};

const osThreadAttr_t imuTask_attributes = {
  .name = "imuTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

const osThreadAttr_t motorTask_attributes = {
  .name = "motorTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

const osThreadAttr_t odomTask_attributes = {
  .name = "odomTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE END Variables */

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
// 移除所有與 MicroROS 相關的 callback 原型
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void);

/**
  * @brief  FreeRTOS initialization
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  // 初始化系統所需的 Mutex 與 Semaphore
  Robot_Init_RTOS_Objects();
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_THREADS */
  // 建立處理上位機通訊的任務 (取代 Task_MicroROS)
  osThreadNew(Task_SerialCom, NULL, &serialTask_attributes);

  // 建立感測器與控制任務
  osThreadNew(Task_IMU,      NULL, &imuTask_attributes);
  osThreadNew(Task_Motor,    NULL, &motorTask_attributes);
  osThreadNew(Task_Odom,     NULL, &odomTask_attributes);
  /* USER CODE END RTOS_THREADS */

  // 建立系統預設任務
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);
}

void StartDefaultTask(void *argument)
{
  for(;;)
  {
    osDelay(1);
  }
}
