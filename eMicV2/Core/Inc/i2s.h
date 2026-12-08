/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    i2s.h
  * @brief   This file contains all the function prototypes for
  *          the i2s.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __I2S_H__
#define __I2S_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "usart.h"
#include <stdbool.h>
/* USER CODE END Includes */

extern I2S_HandleTypeDef hi2s1;

/* USER CODE BEGIN Private defines */

#define AUDIO_BUFFER_SIZE                 2048
#define AUDIO_COMBINE_BUFFER_SIZE         AUDIO_BUFFER_SIZE / 4


/* USER CODE END Private defines */

void MX_I2S1_Init(void);

/* USER CODE BEGIN Prototypes */

void Combine_i2s_to_32Bit(uint16_t startAddress);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __I2S_H__ */

