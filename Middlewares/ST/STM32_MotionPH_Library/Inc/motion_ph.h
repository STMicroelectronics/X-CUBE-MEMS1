/**
  ******************************************************************************
  * @file   motion_ph.h
  * @author MEMS Application Team
  * @brief  Header for motion_ph module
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
#ifndef _MOTION_PH_H_
#define _MOTION_PH_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/** @addtogroup MIDDLEWARES
  * @{
  */

/** @defgroup MOTION_PH MOTION_PH
  * @{
  */

/** @defgroup MOTION_PH_Exported_Types MOTION_PH_Exported_Types
  * @{
  */

/* Exported types ------------------------------------------------------------*/
typedef enum
{
  MAH_NO_ACTIVITY = 0,
  MAH_WALKING     = 1,
  MAH_JOGGING     = 2,
  MAH_BIKING      = 3,
  MAH_OTHER       = 4
} MAH_activity_t;

typedef struct
{
  float             acc_g[3];
  unsigned long int timestamp_ms;
  MAH_activity_t    activity;
} MPH_input_t;

typedef struct
{
  uint8_t  cadence;  /* [steps/min] */
  uint32_t n_steps;
} MPH_output_t;

typedef enum
{
  MPH_SUCCESS = 0,
  MPH_ERROR   = 1
} MPH_return_t;

/**
  * @}
  */

/* Exported variables --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

/** @defgroup MOTION_PH_Exported_Functions MOTION_PH_Exported_Functions
  * @{
  */

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize the MotionPH engine
  * @param  None
  * @retval None
  */
void MotionPH_Initialize(void);

/**
  * @brief  Reset the MotionPH engine
  * @param  None
  * @retval None
  */
void MotionPH_Reset(void);

/**
  * @brief  Process the input data and update the pedometer state
  * @param  data  Algorithm input data
  * @retval None
  */
void MotionPH_Process(const MPH_input_t *data);

/**
  * @brief  Retrieve the current output data
  * @param  data  Algorithm output data
  * @retval None
  */
void MotionPH_GetOutputData(MPH_output_t *data);

/**
  * @brief  Get the library version
  * @param  version  Array of 35 char
  * @retval Number of characters in the version string
  */
uint8_t MotionPH_GetLibVersion(char *version);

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

#endif /* _MOTION_PH_H_ */
