/**
  ******************************************************************************
  * @file    custom_mems_control.h
  * @author  MEMS Software Solutions Team
  * @brief   This file contains the MEMS sensors interface for custom board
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
#ifndef CUSTOM_MEMS_CONTROL_H
#define CUSTOM_MEMS_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "RTE_Components.h"

#if (defined BSP_MOTION_SENSORS)
#include "custom_motion_sensors.h"
#endif /* BSP_MOTION_SENSORS */

#if (defined BSP_ENV_SENSORS)
#include "custom_env_sensors.h"
#endif /* BSP_ENV_SENSORS */

#if (defined BSP_HYBRID_SENSORS)
#include "custom_hybrid_sensors.h"
#endif /* BSP_HYBRID_SENSORS */

typedef struct
{
  int32_t x;
  int32_t y;
  int32_t z;
} MOTION_SENSOR_Axes_t;

void BSP_SENSOR_ACC_Init(void);
void BSP_SENSOR_ACC_Init_Instance(uint8_t AccInstance);
void BSP_SENSOR_GYR_Init(void);
void BSP_SENSOR_GYR_Init_Instance(uint8_t GyrInstance);
void BSP_SENSOR_MAG_Init(void);
void BSP_SENSOR_PRESS_Init(void);
void BSP_SENSOR_TEMP_Init(void);
void BSP_SENSOR_HUM_Init(void);
void BSP_SENSOR_GAS_Init(void);

void BSP_SENSOR_ACC_Enable(void);
void BSP_SENSOR_ACC_Enable_Instance(uint8_t AccInstance);
void BSP_SENSOR_GYR_Enable(void);
void BSP_SENSOR_GYR_Enable_Instance(uint8_t GyrInstance);
void BSP_SENSOR_MAG_Enable(void);
void BSP_SENSOR_PRESS_Enable(void);
void BSP_SENSOR_TEMP_Enable(void);
void BSP_SENSOR_HUM_Enable(void);
void BSP_SENSOR_GAS_Enable(void);

void BSP_SENSOR_ACC_Disable(void);
void BSP_SENSOR_ACC_Disable_Instance(uint8_t AccInstance);
void BSP_SENSOR_GYR_Disable(void);
void BSP_SENSOR_GYR_Disable_Instance(uint8_t GyrInstance);
void BSP_SENSOR_MAG_Disable(void);
void BSP_SENSOR_PRESS_Disable(void);
void BSP_SENSOR_TEMP_Disable(void);
void BSP_SENSOR_HUM_Disable(void);
void BSP_SENSOR_GAS_Disable(void);

void BSP_SENSOR_ACC_GetAxes(MOTION_SENSOR_Axes_t *Axes);
void BSP_SENSOR_ACC_GetAxes_Instance(uint8_t AccInstance, MOTION_SENSOR_Axes_t *Axes);
void BSP_SENSOR_GYR_GetAxes(MOTION_SENSOR_Axes_t *Axes);
void BSP_SENSOR_GYR_GetAxes_Instance(uint8_t GyrInstance, MOTION_SENSOR_Axes_t *Axes);
void BSP_SENSOR_MAG_GetAxes(MOTION_SENSOR_Axes_t *Axes);
void BSP_SENSOR_PRESS_GetValue(float *Value);
void BSP_SENSOR_TEMP_GetValue(float *Value);
void BSP_SENSOR_HUM_GetValue(float *Value);
void BSP_SENSOR_GAS_GetValue(float *Value);

void BSP_SENSOR_ACC_SetOutputDataRate(float Odr);
void BSP_SENSOR_ACC_SetOutputDataRate_Instance(uint8_t AccInstance, float Odr);
void BSP_SENSOR_GYR_SetOutputDataRate(float Odr);
void BSP_SENSOR_GYR_SetOutputDataRate_Instance(uint8_t GyrInstance, float Odr);
void BSP_SENSOR_MAG_SetOutputDataRate(float Odr);
void BSP_SENSOR_PRESS_SetOutputDataRate(float Odr);
void BSP_SENSOR_TEMP_SetOutputDataRate(float Odr);
void BSP_SENSOR_HUM_SetOutputDataRate(float Odr);

void BSP_SENSOR_ACC_GetOutputDataRate(float *Odr);
void BSP_SENSOR_ACC_GetOutputDataRate_Instance(uint8_t AccInstance, float *Odr);
void BSP_SENSOR_GYR_GetOutputDataRate(float *Odr);
void BSP_SENSOR_GYR_GetOutputDataRate_Instance(uint8_t GyrInstance, float *Odr);
void BSP_SENSOR_MAG_GetOutputDataRate(float *Odr);
void BSP_SENSOR_PRESS_GetOutputDataRate(float *Odr);
void BSP_SENSOR_TEMP_GetOutputDataRate(float *Odr);
void BSP_SENSOR_HUM_GetOutputDataRate(float *Odr);

void BSP_SENSOR_ACC_SetFullScale(int32_t Fullscale);
void BSP_SENSOR_ACC_SetFullScale_Instance(uint8_t AccInstance, int32_t Fullscale);
void BSP_SENSOR_GYR_SetFullScale(int32_t Fullscale);
void BSP_SENSOR_GYR_SetFullScale_Instance(uint8_t GyrInstance, int32_t Fullscale);
void BSP_SENSOR_MAG_SetFullScale(int32_t Fullscale);

void BSP_SENSOR_ACC_GetFullScale(int32_t *Fullscale);
void BSP_SENSOR_ACC_GetFullScale_Instance(uint8_t AccInstance, int32_t *Fullscale);
void BSP_SENSOR_GYR_GetFullScale(int32_t *Fullscale);
void BSP_SENSOR_GYR_GetFullScale_Instance(uint8_t GyrInstance, int32_t *Fullscale);
void BSP_SENSOR_MAG_GetFullScale(int32_t *Fullscale);

#ifdef __cplusplus
}
#endif

#endif /* CUSTOM_MEMS_CONTROL_H */
