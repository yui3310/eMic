/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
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

#include "tcp.h"
#include "i2s.h"
#include "usart.h"
#include "wifi.h"
#include <stdint.h>
#include <string.h>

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

extern volatile uint16_t g_audioBuffer[AUDIO_BUFFER_SIZE];
extern volatile int32_t g_audioCombineBuffer[AUDIO_COMBINE_BUFFER_SIZE];;
bool isReceiveAudio = false;
bool isInit = false;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for InitDevice */
osThreadId_t InitDeviceHandle;
const osThreadAttr_t InitDevice_attributes = {
  .name = "InitDevice",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for ReceiveCommand */
osThreadId_t ReceiveCommandHandle;
const osThreadAttr_t ReceiveCommand_attributes = {
  .name = "ReceiveCommand",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void Init_Device(void *argument);
void Receive_Command(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of InitDevice */
  InitDeviceHandle = osThreadNew(Init_Device, NULL, &InitDevice_attributes);

  /* creation of ReceiveCommand */
  ReceiveCommandHandle = osThreadNew(Receive_Command, NULL, &ReceiveCommand_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_Init_Device */
/**
* @brief Function implementing the InitDevice thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Init_Device */
void Init_Device(void *argument)
{
  /* USER CODE BEGIN Init_Device */
  /* Infinite loop */

  //printf("Start\n");
  wifi_init(station);
  tcp_init("192.168.0.157", "8080");
  
  //init audio memory
  memset(g_audioBuffer, 0, sizeof(g_audioBuffer));
  memset(g_audioCombineBuffer, 0, sizeof(g_audioCombineBuffer));

  //start i2s
  HAL_I2S_Receive_DMA(&hi2s1, g_audioBuffer, AUDIO_BUFFER_SIZE / 2);
  osDelay(30);    //warm-up ICS-43434

  //send ok to server
  uint8_t ok[] = "ok";
  HAL_UART_Transmit(&huart1, ok, sizeof(ok), 100);

  isInit = true;

  

  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END Init_Device */
}

/* USER CODE BEGIN Header_Receive_Command */
/**
* @brief Function implementing the ReceiveCommand thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Receive_Command */
void Receive_Command(void *argument)
{
  /* USER CODE BEGIN Receive_Command */
  /* Infinite loop */
  for(;;)
  {
    if(!isInit)
      goto delay;
    
    uint8_t cmd[20];
    memset(cmd, 0, sizeof(cmd));

    HAL_UART_Receive(&huart1, cmd, sizeof(cmd), 100);

    if(strcmp((const char*)cmd, "1") == 0)
    {
      printf("[SEND] send audio data");
      isReceiveAudio = true;
    }
    else if(strcmp((const char*)cmd, "-1") == 0)
    {
      printf("[SEND - STOP] stop send audio data");
      isReceiveAudio = false;
    }

    if(strlen((const char*)cmd) > 0)
      printf("%s\n", cmd);

delay:
    osDelay(1);
  }
  /* USER CODE END Receive_Command */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  if(!isReceiveAudio)
    return;

  Combine_i2s_to_32Bit(0);
  tcp_send((uint8_t*)g_audioCombineBuffer, AUDIO_BUFFER_SIZE / 2);
}

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  if(!isReceiveAudio)
    return;

  Combine_i2s_to_32Bit(AUDIO_BUFFER_SIZE / 2);

  int32_t *p = g_audioCombineBuffer;
  p += AUDIO_COMBINE_BUFFER_SIZE / 2;
  tcp_send((uint8_t*)p, AUDIO_BUFFER_SIZE / 2);
  
}

/* USER CODE END Application */

