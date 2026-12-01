/**
  ******************************************************************************
  * @file    custom_mems_control.c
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

#include "custom_mems_conf.h"
#include "custom_mems_conf_app.h"
#include "custom_mems_control.h"

#define BSP_SENSOR_ACC_INSTANCES_MAX  IMU_MAX
#define BSP_SENSOR_ACC_INSTANCE_NONE  0xFFFFFFFFU

#define BSP_SENSOR_GYR_INSTANCES_MAX  IMU_MAX
#define BSP_SENSOR_GYR_INSTANCE_NONE  0xFFFFFFFFU

/**
  * @brief  Get accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @retval Accelerometer instance
  */
static uint32_t BSP_SENSOR_ACC_GetInstance(uint8_t AccInstance)
{
  uint32_t instance = BSP_SENSOR_ACC_INSTANCE_NONE;

  switch (AccInstance)
  {
    case 0:
#ifdef CUSTOM_ACC_INSTANCE_0
      instance = CUSTOM_ACC_INSTANCE_0;
#endif /* CUSTOM_ACC_INSTANCE_0 */
      break;

    case 1:
#ifdef CUSTOM_ACC_INSTANCE_1
      instance = CUSTOM_ACC_INSTANCE_1;
#endif /* CUSTOM_ACC_INSTANCE_1 */
      break;

    case 2:
#ifdef CUSTOM_ACC_INSTANCE_2
      instance = CUSTOM_ACC_INSTANCE_2;
#endif /* CUSTOM_ACC_INSTANCE_2 */
      break;

    case 3:
#ifdef CUSTOM_ACC_INSTANCE_3
      instance = CUSTOM_ACC_INSTANCE_3;
#endif /* CUSTOM_ACC_INSTANCE_3 */
      break;

    default:
      break;
  }

  return instance;
}

/**
  * @brief  Get gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @retval Gyroscope instance
  */
static uint32_t BSP_SENSOR_GYR_GetInstance(uint8_t GyrInstance)
{
  uint32_t instance = BSP_SENSOR_GYR_INSTANCE_NONE;

  switch (GyrInstance)
  {
    case 0:
#ifdef CUSTOM_GYR_INSTANCE_0
      instance = CUSTOM_GYR_INSTANCE_0;
#endif /* CUSTOM_GYR_INSTANCE_0 */
      break;

    case 1:
#ifdef CUSTOM_GYR_INSTANCE_1
      instance = CUSTOM_GYR_INSTANCE_1;
#endif /* CUSTOM_GYR_INSTANCE_1 */
      break;

    case 2:
#ifdef CUSTOM_GYR_INSTANCE_2
      instance = CUSTOM_GYR_INSTANCE_2;
#endif /* CUSTOM_GYR_INSTANCE_2 */
      break;

    case 3:
#ifdef CUSTOM_GYR_INSTANCE_3
      instance = CUSTOM_GYR_INSTANCE_3;
#endif /* CUSTOM_GYR_INSTANCE_3 */
      break;

    default:
      break;
  }

  return instance;
}

/**
  * @brief  Initializes accelerometer
  * @param  None
  * @retval None
  */
void BSP_SENSOR_ACC_Init(void)
{
  uint8_t acc_instance;

  for (acc_instance = 0U; acc_instance < BSP_SENSOR_ACC_INSTANCES_MAX; acc_instance++)
  {
    BSP_SENSOR_ACC_Init_Instance(acc_instance);
  }
}

/**
  * @brief  Initializes accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @retval None
  */
void BSP_SENSOR_ACC_Init_Instance(uint8_t AccInstance)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_SENSOR_Init(instance, HYBRID_ACCELERO);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Init(instance, MOTION_ACCELERO);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Initializes gyroscope
  * @param  None
  * @retval None
  */
void BSP_SENSOR_GYR_Init(void)
{
  uint8_t gyr_instance;

  for (gyr_instance = 0U; gyr_instance < BSP_SENSOR_GYR_INSTANCES_MAX; gyr_instance++)
  {
    BSP_SENSOR_GYR_Init_Instance(gyr_instance);
  }
}

/**
  * @brief  Initializes gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @retval None
  */
void BSP_SENSOR_GYR_Init_Instance(uint8_t GyrInstance)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Init(instance, MOTION_GYRO);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Initializes magnetometer
  * @param  None
  * @retval None
  */
void BSP_SENSOR_MAG_Init(void)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_Init(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Initializes pressure sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_PRESS_Init(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Init(CUSTOM_PRESS_INSTANCE_0, ENV_PRESSURE);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Initializes temperature sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_TEMP_Init(void)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_SENSOR_Init(CUSTOM_TEMP_INSTANCE_0, HYBRID_TEMPERATURE);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Init(CUSTOM_TEMP_INSTANCE_0, ENV_TEMPERATURE);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Initializes humidity sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_HUM_Init(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Init(CUSTOM_HUM_INSTANCE_0, ENV_HUMIDITY);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Initializes gas sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_GAS_Init(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_GAS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Init(CUSTOM_GAS_INSTANCE_0, ENV_GAS);
#endif /* CUSTOM_GAS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Enables accelerometer
  * @param  None
  * @retval None
  */
void BSP_SENSOR_ACC_Enable(void)
{
  uint8_t acc_instance;

  for (acc_instance = 0U; acc_instance < BSP_SENSOR_ACC_INSTANCES_MAX; acc_instance++)
  {
    BSP_SENSOR_ACC_Enable_Instance(acc_instance);
  }
}

/**
  * @brief  Enables accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @retval None
  */
void BSP_SENSOR_ACC_Enable_Instance(uint8_t AccInstance)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_Enable(instance, HYBRID_ACCELERO);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Enable(instance, MOTION_ACCELERO);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Enables gyroscope
  * @param  None
  * @retval None
  */
void BSP_SENSOR_GYR_Enable(void)
{
  uint8_t gyr_instance;

  for (gyr_instance = 0U; gyr_instance < BSP_SENSOR_GYR_INSTANCES_MAX; gyr_instance++)
  {
    BSP_SENSOR_GYR_Enable_Instance(gyr_instance);
  }
}

/**
  * @brief  Enables gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @retval None
  */
void BSP_SENSOR_GYR_Enable_Instance(uint8_t GyrInstance)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Enable(instance, MOTION_GYRO);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Enables magnetometer
  * @param  None
  * @retval None
  */
void BSP_SENSOR_MAG_Enable(void)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_Enable(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Enables pressure sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_PRESS_Enable(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Enable(CUSTOM_PRESS_INSTANCE_0, ENV_PRESSURE);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Enables temperature sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_TEMP_Enable(void)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_ENV_SENSOR_Enable(CUSTOM_TEMP_INSTANCE_0, HYBRID_TEMPERATURE);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Enable(CUSTOM_TEMP_INSTANCE_0, ENV_TEMPERATURE);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Enables humidity sensors
  * @param  None
  * @retval None
  */
void BSP_SENSOR_HUM_Enable(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Enable(CUSTOM_HUM_INSTANCE_0, ENV_HUMIDITY);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Enables gas sensors
  * @param  None
  * @retval None
  */
void BSP_SENSOR_GAS_Enable(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_GAS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Enable(CUSTOM_GAS_INSTANCE_0, ENV_GAS);
#endif /* CUSTOM_GAS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Disables accelerometer
  * @param  None
  * @retval None
  */
void BSP_SENSOR_ACC_Disable(void)
{
  uint8_t acc_instance;

  for (acc_instance = 0U; acc_instance < BSP_SENSOR_ACC_INSTANCES_MAX; acc_instance++)
  {
    BSP_SENSOR_ACC_Disable_Instance(acc_instance);
  }
}

/**
  * @brief  Disables accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @retval None
  */
void BSP_SENSOR_ACC_Disable_Instance(uint8_t AccInstance)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_Disable(instance, HYBRID_ACCELERO);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Disable(instance, MOTION_ACCELERO);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Disables gyroscope
  * @param  None
  * @retval None
  */
void BSP_SENSOR_GYR_Disable(void)
{
  uint8_t gyr_instance;

  for (gyr_instance = 0U; gyr_instance < BSP_SENSOR_GYR_INSTANCES_MAX; gyr_instance++)
  {
    BSP_SENSOR_GYR_Disable_Instance(gyr_instance);
  }
}

/**
  * @brief  Disables gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @retval None
  */
void BSP_SENSOR_GYR_Disable_Instance(uint8_t GyrInstance)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Disable(instance, MOTION_GYRO);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Disables magnetometer
  * @param  None
  * @retval None
  */
void BSP_SENSOR_MAG_Disable(void)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_Disable(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Disables pressure sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_PRESS_Disable(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Disable(CUSTOM_PRESS_INSTANCE_0, ENV_PRESSURE);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Disables temperature sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_TEMP_Disable(void)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_ENV_SENSOR_Disable(CUSTOM_TEMP_INSTANCE_0, HYBRID_TEMPERATURE);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Disable(CUSTOM_TEMP_INSTANCE_0, ENV_TEMPERATURE);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Disables humidity sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_HUM_Disable(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Disable(CUSTOM_HUM_INSTANCE_0, ENV_HUMIDITY);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Disables gas sensor
  * @param  None
  * @retval None
  */
void BSP_SENSOR_GAS_Disable(void)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_GAS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Disable(CUSTOM_GAS_INSTANCE_0, ENV_GAS);
#endif /* CUSTOM_GAS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get accelerometer data
  * @param  Axes pointer to axes data structure
  * @retval None
  */
void BSP_SENSOR_ACC_GetAxes(MOTION_SENSOR_Axes_t *Axes)
{
  BSP_SENSOR_ACC_GetAxes_Instance(0U, Axes);
}

/**
  * @brief  Get accelerometer instance data
  * @param  AccInstance Accelerometer instance index
  * @param  Axes pointer to axes data structure
  * @retval None
  */
void BSP_SENSOR_ACC_GetAxes_Instance(uint8_t AccInstance, MOTION_SENSOR_Axes_t *Axes)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  Axes->x = 0;
  Axes->y = 0;
  Axes->z = 0;

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_GetAxes(instance, HYBRID_ACCELERO, (CUSTOM_HYBRID_MOTION_SENSOR_Axes_t *)Axes);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_GetAxes(instance, MOTION_ACCELERO, (CUSTOM_MOTION_SENSOR_Axes_t *)Axes);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Get gyroscope data
  * @param  Axes pointer to axes data structure
  * @retval None
  */
void BSP_SENSOR_GYR_GetAxes(MOTION_SENSOR_Axes_t *Axes)
{
  BSP_SENSOR_GYR_GetAxes_Instance(0U, Axes);
}

/**
  * @brief  Get gyroscope instance data
  * @param  GyrInstance Gyroscope instance index
  * @param  Axes pointer to axes data structure
  * @retval None
  */
void BSP_SENSOR_GYR_GetAxes_Instance(uint8_t GyrInstance, MOTION_SENSOR_Axes_t *Axes)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  Axes->x = 0;
  Axes->y = 0;
  Axes->z = 0;

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_GetAxes(instance, MOTION_GYRO, (CUSTOM_MOTION_SENSOR_Axes_t *)Axes);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Get magnetometer data
  * @param  Axes pointer to axes data structure
  * @retval None
  */
void BSP_SENSOR_MAG_GetAxes(MOTION_SENSOR_Axes_t *Axes)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_GetAxes(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO, (CUSTOM_MOTION_SENSOR_Axes_t *)Axes);
#else
  Axes->x = 0;
  Axes->y = 0;
  Axes->z = 0;
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Get pressure sensor data
  * @param  Value pointer to pressure value
  * @retval None
  */
void BSP_SENSOR_PRESS_GetValue(float *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetValue(CUSTOM_PRESS_INSTANCE_0, ENV_PRESSURE, Value);
#else
  *Value = 0.0f;
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get temperature sensor data
  * @param  Value pointer to temperature value
  * @retval None
  */
void BSP_SENSOR_TEMP_GetValue(float *Value)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_ENV_SENSOR_GetValue(CUSTOM_TEMP_INSTANCE_0, HYBRID_TEMPERATURE, Value);
#else
  *Value = 0.0f;
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetValue(CUSTOM_TEMP_INSTANCE_0, ENV_TEMPERATURE, Value);
#else
  *Value = 0.0f;
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Get humidity sensor data
  * @param  Value pointer to humidity value
  * @retval None
  */
void BSP_SENSOR_HUM_GetValue(float *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetValue(CUSTOM_HUM_INSTANCE_0, ENV_HUMIDITY, Value);
#else
  *Value = 0.0f;
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get gas sensor data
  * @param  Value pointer to gas value
  * @retval None
  */
void BSP_SENSOR_GAS_GetValue(float *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_GAS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetValue(CUSTOM_GAS_INSTANCE_0, ENV_GAS, Value);
#else
  *Value = 0.0f;
#endif /* CUSTOM_GAS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set output data rate for accelerometer
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_ACC_SetOutputDataRate(float Odr)
{
  uint8_t acc_instance;

  for (acc_instance = 0U; acc_instance < BSP_SENSOR_ACC_INSTANCES_MAX; acc_instance++)
  {
    BSP_SENSOR_ACC_SetOutputDataRate_Instance(acc_instance, Odr);
  }
}

/**
  * @brief  Set output data rate for accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_ACC_SetOutputDataRate_Instance(uint8_t AccInstance, float Odr)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_SetOutputDataRate(instance, HYBRID_ACCELERO, Odr);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_SetOutputDataRate(instance, MOTION_ACCELERO, Odr);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Set output data rate for gyroscope
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_GYR_SetOutputDataRate(float Odr)
{
  uint8_t gyr_instance;

  for (gyr_instance = 0U; gyr_instance < BSP_SENSOR_GYR_INSTANCES_MAX; gyr_instance++)
  {
    BSP_SENSOR_GYR_SetOutputDataRate_Instance(gyr_instance, Odr);
  }
}

/**
  * @brief  Set output data rate for gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_GYR_SetOutputDataRate_Instance(uint8_t GyrInstance, float Odr)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_SetOutputDataRate(instance, MOTION_GYRO, Odr);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Set output data rate for magnetometer
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_MAG_SetOutputDataRate(float Odr)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_SetOutputDataRate(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO, Odr);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Set output data rate for pressure sensor
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_PRESS_SetOutputDataRate(float Odr)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_SetOutputDataRate(CUSTOM_PRESS_INSTANCE_0, ENV_PRESSURE, Odr);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set output data rate for temperature sensors
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_TEMP_SetOutputDataRate(float Odr)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_ENV_SENSOR_SetOutputDataRate(CUSTOM_TEMP_INSTANCE_0, HYBRID_TEMPERATURE, Odr);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_SetOutputDataRate(CUSTOM_TEMP_INSTANCE_0, ENV_TEMPERATURE, Odr);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Set output data rate for humidity sensor
  * @param  Odr Output Data Rate value to be set
  * @retval None
  */
void BSP_SENSOR_HUM_SetOutputDataRate(float Odr)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_SetOutputDataRate(CUSTOM_HUM_INSTANCE_0, ENV_HUMIDITY, Odr);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get output data rate for accelerometer
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_ACC_GetOutputDataRate(float *Odr)
{
  BSP_SENSOR_ACC_GetOutputDataRate_Instance(0U, Odr);
}

/**
  * @brief  Get output data rate for accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_ACC_GetOutputDataRate_Instance(uint8_t AccInstance, float *Odr)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  *Odr = 0.0f;

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_GetOutputDataRate(instance, HYBRID_ACCELERO, Odr);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_GetOutputDataRate(instance, MOTION_ACCELERO, Odr);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Get output data rate for gyroscope
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_GYR_GetOutputDataRate(float *Odr)
{
  BSP_SENSOR_GYR_GetOutputDataRate_Instance(0U, Odr);
}

/**
  * @brief  Get output data rate for gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_GYR_GetOutputDataRate_Instance(uint8_t GyrInstance, float *Odr)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  *Odr = 0.0f;

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_GetOutputDataRate(instance, MOTION_GYRO, Odr);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Get output data rate for magnetometer
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_MAG_GetOutputDataRate(float *Odr)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_GetOutputDataRate(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO, Odr);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Get output data rate for pressure sensor
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_PRESS_GetOutputDataRate(float *Odr)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetOutputDataRate(CUSTOM_PRESS_INSTANCE_0, ENV_PRESSURE, Odr);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get output data rate for temperature sensors
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_TEMP_GetOutputDataRate(float *Odr)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_ENV_SENSOR_GetOutputDataRate(CUSTOM_TEMP_INSTANCE_0, HYBRID_TEMPERATURE, Odr);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetOutputDataRate(CUSTOM_TEMP_INSTANCE_0, ENV_TEMPERATURE, Odr);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Get output data rate for humidity sensor
  * @param  Odr Output Data Rate value
  * @retval None
  */
void BSP_SENSOR_HUM_GetOutputDataRate(float *Odr)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_GetOutputDataRate(CUSTOM_HUM_INSTANCE_0, ENV_HUMIDITY, Odr);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set full scale for accelerometer
  * @param  Fullscale Fullscale value to be set
  * @retval None
  */
void BSP_SENSOR_ACC_SetFullScale(int32_t Fullscale)
{
  uint8_t acc_instance;

  for (acc_instance = 0U; acc_instance < BSP_SENSOR_ACC_INSTANCES_MAX; acc_instance++)
  {
    BSP_SENSOR_ACC_SetFullScale_Instance(acc_instance, Fullscale);
  }
}

/**
  * @brief  Set full scale for accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @param  Fullscale Fullscale value to be set
  * @retval None
  */
void BSP_SENSOR_ACC_SetFullScale_Instance(uint8_t AccInstance, int32_t Fullscale)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_SetFullScale(instance, HYBRID_ACCELERO, Fullscale);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_SetFullScale(instance, MOTION_ACCELERO, Fullscale);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Set full scale for gyroscope
  * @param  Fullscale Fullscale value to be set
  * @retval None
  */
void BSP_SENSOR_GYR_SetFullScale(int32_t Fullscale)
{
  uint8_t gyr_instance;

  for (gyr_instance = 0U; gyr_instance < BSP_SENSOR_GYR_INSTANCES_MAX; gyr_instance++)
  {
    BSP_SENSOR_GYR_SetFullScale_Instance(gyr_instance, Fullscale);
  }
}

/**
  * @brief  Set full scale for gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @param  Fullscale Fullscale value to be set
  * @retval None
  */
void BSP_SENSOR_GYR_SetFullScale_Instance(uint8_t GyrInstance, int32_t Fullscale)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_SetFullScale(instance, MOTION_GYRO, Fullscale);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Set full scale for magnetometer
  * @param  Fullscale Fullscale value to be set
  * @retval None
  */
void BSP_SENSOR_MAG_SetFullScale(int32_t Fullscale)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_SetFullScale(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO, Fullscale);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Get full scale for accelerometer
  * @param  Fullscale Fullscale value
  * @retval None
  */
void BSP_SENSOR_ACC_GetFullScale(int32_t *Fullscale)
{
  BSP_SENSOR_ACC_GetFullScale_Instance(0U, Fullscale);
}

/**
  * @brief  Get full scale for accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @param  Fullscale Fullscale value
  * @retval None
  */
void BSP_SENSOR_ACC_GetFullScale_Instance(uint8_t AccInstance, int32_t *Fullscale)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  *Fullscale = 0;

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_MOTION_SENSOR_GetFullScale(instance, HYBRID_ACCELERO, Fullscale);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_GetFullScale(instance, MOTION_ACCELERO, Fullscale);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Get full scale for gyroscope
  * @param  Fullscale Fullscale value
  * @retval None
  */
void BSP_SENSOR_GYR_GetFullScale(int32_t *Fullscale)
{
  BSP_SENSOR_GYR_GetFullScale_Instance(0U, Fullscale);
}

/**
  * @brief  Get full scale for gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @param  Fullscale Fullscale value
  * @retval None
  */
void BSP_SENSOR_GYR_GetFullScale_Instance(uint8_t GyrInstance, int32_t *Fullscale)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  *Fullscale = 0;

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_GetFullScale(instance, MOTION_GYRO, Fullscale);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Get full scale for magnetometer
  * @param  Fullscale Fullscale value
  * @retval None
  */
void BSP_SENSOR_MAG_GetFullScale(int32_t *Fullscale)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_GetFullScale(CUSTOM_MAG_INSTANCE_0, MOTION_MAGNETO, Fullscale);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}
