/**
  ******************************************************************************
  * @file   motion_ah.h
  * @author MEMS Application Team
  * @brief  Header for motion_ah module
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
#ifndef _MOTION_AH_H_
#define _MOTION_AH_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/** @addtogroup MIDDLEWARES
  * @{
  */

/** @defgroup MOTION_AH MOTION_AH
  * @{
  */

/** @defgroup MOTION_AH_Exported_Types MOTION_AH_Exported_Types
  * @{
  */

/* Exported types ------------------------------------------------------------*/
typedef struct
{
  float             acc_g[3];
  unsigned long int timestamp_ms;
} MAH_input_t;

typedef enum
{
  MAH_NO_ACTIVITY = 0,
  MAH_WALKING     = 1,
  MAH_JOGGING     = 2,
  MAH_BIKING      = 3,
  MAH_OTHER       = 4
} MAH_activity_t;

typedef enum
{
  MAH_SUCCESS = 0,
  MAH_ERROR   = 1
} MAH_return_t;

/**
  * @}
  */

/* Exported variables --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

/** @defgroup MOTION_AH_Exported_Functions MOTION_AH_Exported_Functions
  * @{
  */

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize the MotionAH engine
  * @param  None
  * @retval None
  */
void MotionAH_Initialize(void);

/**
  * @brief  Process the input data and update the activity recognition state
  * @param  data  Algorithm input data
  * @retval None
  */
void MotionAH_Process(const MAH_input_t *data);

/**
  * @brief  Retrieve the current recognized activity
  * @param  activity  Current recognized activity
  * @retval None
  */
void MotionAH_GetActivity(MAH_activity_t *activity);

/**
  * @brief  Get the library version
  * @param  version  Array of 35 char
  * @retval Number of characters in the version string
  */
uint8_t MotionAH_GetLibVersion(char *version);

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

#endif /* _MOTION_AH_H_ */
