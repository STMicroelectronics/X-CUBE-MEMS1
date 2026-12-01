/**
  ******************************************************************************
  * @file    motion_ph_manager.h
  * @author  MEMS Software Solutions Team
  * @brief   This file contains definitions for the motion_ph_manager.c file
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
#ifndef MOTION_PH_MANAGER_H
#define MOTION_PH_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "string.h"
#include "motion_ph.h"
#include "main.h"
#include "custom_mems_control.h"

/* Extern variables ----------------------------------------------------------*/
/* Exported Macros -----------------------------------------------------------*/
/* Exported Types ------------------------------------------------------------*/
/* Imported Variables --------------------------------------------------------*/
/* Exported Functions Prototypes ---------------------------------------------*/
void MotionPH_manager_init(void);
void MotionPH_manager_reset(void);
void MotionPH_manager_process(const MPH_input_t *data);
void MotionPH_manager_get_output_data(MPH_output_t *data);
void MotionPH_manager_get_version(char *version, int32_t *length);
void MotionPH_manager_transform_data(char orientation[], float data[]);

#ifdef __cplusplus
}
#endif

#endif /* MOTION_PH_MANAGER_H */
