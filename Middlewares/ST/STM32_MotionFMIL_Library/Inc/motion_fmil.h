/**
  ******************************************************************************
  * @file    motion_fmil.h
  * @author  MEMS Application Team
  * @brief   Header for motion_fmil module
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _MOTION_FMIL_H_
#define _MOTION_FMIL_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/** @addtogroup MIDDLEWARES
  * @{
  */

/** @defgroup MOTION_FMIL MOTION_FMIL
  * @{
  */

/* Exported constants --------------------------------------------------------*/
#define MFMIL_MAX_IMU   4  /* Maximum number of IMUs supported by the library */
#define MFMIL_NUM_AXES  3  /* Number of the axis of the IMUs */

/* Exported types ------------------------------------------------------------*/
typedef struct
{
  float acc[MFMIL_MAX_IMU][MFMIL_NUM_AXES];   /* Acceleration [g] */
  float gyro[MFMIL_MAX_IMU][MFMIL_NUM_AXES];  /* Angular rate [dps] */
} MFMIL_input_t;

typedef struct
{
  float acc[MFMIL_NUM_AXES];   /* Acceleration [g] */
  float gyro[MFMIL_NUM_AXES];  /* Angular rate [dps] */
} MFMIL_output_t;

/**
  * @}
  */

/* Exported variables --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

/** @defgroup MOTION_FMIL_Exported_Functions MOTION_FMIL_Exported_Functions
  * @{
  */

/* Exported functions ------------------------------------------------------- */

/**
  * @brief  Initialize the MotionFMIL engine
  * @param  count  Number of IMUs used (can be 2 or 4)
  * @retval None
  */
void MotionFMIL_initialize(int count);

/**
  * @brief  Run one step of the algorithm
  * @param  data  structure containing input data
  * @retval None
  */
void MotionFMIL_run(MFMIL_input_t *data);

/**
  * @brief  Get fused IMUs data after execution of one algorithm step
  * @param  data  structure containing output data
  * @retval None
  */
void MotionFMIL_getFused_IMU_Data(MFMIL_output_t *data);

/**
  * @brief  Get the library version
  * @param  version  pointer to an array of 35 char
  * @retval Number of characters in the version string
  */
uint8_t MotionFMIL_GetLibVersion(char *version);

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* _MOTION_FMIL_H_ */
