/**
  ******************************************************************************
  * @file    motion_ah_manager.h
  * @author  MEMS Software Solutions Team
  * @brief   This file contains definitions for the motion_ah_manager.c file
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
#ifndef MOTION_AH_MANAGER_H
#define MOTION_AH_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "string.h"
#include "motion_ah.h"
#include "main.h"
#include "custom_mems_control.h"

/* Extern variables ----------------------------------------------------------*/
/* Exported Macros -----------------------------------------------------------*/
/* Exported Types ------------------------------------------------------------*/
/* Imported Variables --------------------------------------------------------*/
/* Exported Functions Prototypes ---------------------------------------------*/
void MotionAH_manager_init(void);
void MotionAH_manager_process(const MAH_input_t *data);
void MotionAH_manager_get_activity(MAH_activity_t *activity);
void MotionAH_manager_get_version(char *version, int32_t *length);
void MotionAH_manager_transform_data(char orientation[], float data[]);

#ifdef __cplusplus
}
#endif

#endif /* MOTION_AH_MANAGER_H */
