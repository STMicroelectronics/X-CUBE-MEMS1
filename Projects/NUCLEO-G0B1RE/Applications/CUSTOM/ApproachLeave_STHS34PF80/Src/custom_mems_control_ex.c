/**
  ******************************************************************************
  * @file    custom_mems_control_ex.c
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
#include "custom_mems_control_ex.h"

#define BSP_SENSOR_ACC_INSTANCE_NONE  0xFFFFFFFFU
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
  * @brief  Get the register value from accelerometer
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_ACC_Read_Register(uint8_t Reg, uint8_t *Data)
{
  BSP_SENSOR_ACC_Read_Register_Instance(0U, Reg, Data);
}

/**
  * @brief  Get the register value from accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_ACC_Read_Register_Instance(uint8_t AccInstance, uint8_t Reg, uint8_t *Data)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_SENSOR_Read_Register(instance, Reg, Data);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Read_Register(instance, Reg, Data);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Get the register value from gyroscope
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_GYR_Read_Register(uint8_t Reg, uint8_t *Data)
{
  BSP_SENSOR_GYR_Read_Register_Instance(0U, Reg, Data);
}

/**
  * @brief  Get the register value from gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_GYR_Read_Register_Instance(uint8_t GyrInstance, uint8_t Reg, uint8_t *Data)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Read_Register(instance, Reg, Data);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Get the register value from magnetometer
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_MAG_Read_Register(uint8_t Reg, uint8_t *Data)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_Read_Register(CUSTOM_MAG_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Get the register value from pressure sensor
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_PRESS_Read_Register(uint8_t Reg, uint8_t *Data)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Read_Register(CUSTOM_PRESS_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get the register value from temperature sensor
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_Read_Register(uint8_t Reg, uint8_t *Data)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_SENSOR_Read_Register(CUSTOM_TEMP_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Read_Register(CUSTOM_TEMP_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Get the register value from humidity sensor
  * @param  Reg address to be read
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_HUM_Read_Register(uint8_t Reg, uint8_t *Data)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Read_Register(CUSTOM_HUM_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set the register value in accelerometer
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_ACC_Write_Register(uint8_t Reg, uint8_t Data)
{
  BSP_SENSOR_ACC_Write_Register_Instance(0U, Reg, Data);
}

/**
  * @brief  Set the register value in accelerometer instance
  * @param  AccInstance Accelerometer instance index
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_ACC_Write_Register_Instance(uint8_t AccInstance, uint8_t Reg, uint8_t Data)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

  if (instance != BSP_SENSOR_ACC_INSTANCE_NONE)
  {
#if (defined BSP_HYBRID_SENSORS)
    (void)CUSTOM_HYBRID_SENSOR_Write_Register(instance, Reg, Data);
#elif (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Write_Register(instance, Reg, Data);
#else
#endif /* BSP_HYBRID_SENSORS */
  }
}

/**
  * @brief  Set the register value in gyroscope
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_GYR_Write_Register(uint8_t Reg, uint8_t Data)
{
  BSP_SENSOR_GYR_Write_Register_Instance(0U, Reg, Data);
}

/**
  * @brief  Set the register value in gyroscope instance
  * @param  GyrInstance Gyroscope instance index
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_GYR_Write_Register_Instance(uint8_t GyrInstance, uint8_t Reg, uint8_t Data)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

  if (instance != BSP_SENSOR_GYR_INSTANCE_NONE)
  {
#if (defined BSP_MOTION_SENSORS)
    (void)CUSTOM_MOTION_SENSOR_Write_Register(instance, Reg, Data);
#endif /* BSP_MOTION_SENSORS */
  }
}

/**
  * @brief  Set the register value in magnetometer
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_MAG_Write_Register(uint8_t Reg, uint8_t Data)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  (void)CUSTOM_MOTION_SENSOR_Write_Register(CUSTOM_MAG_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Set the register value in pressure sensor
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_PRESS_Write_Register(uint8_t Reg, uint8_t Data)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_PRESS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Write_Register(CUSTOM_PRESS_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_PRESS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set the register value in temperature sensor
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_TEMP_Write_Register(uint8_t Reg, uint8_t Data)
{
#if (defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_HYBRID_SENSOR_Write_Register(CUSTOM_TEMP_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#elif (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Write_Register(CUSTOM_TEMP_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#else
#endif /* BSP_HYBRID_SENSORS */
}

/**
  * @brief  Set the register value in humidity sensor
  * @param  Reg address to be read
  * @param  Data value to be written
  * @retval None
  */
void BSP_SENSOR_HUM_Write_Register(uint8_t Reg, uint8_t Data)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_HUM_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Write_Register(CUSTOM_HUM_INSTANCE_0, Reg, Data);
#endif /* CUSTOM_HUM_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

#if ((defined CUSTOM_ALGOBUILDER_FW_TEMPLATE) || (defined CUSTOM_DATALOGFUSION_DEMO) || \
     (defined CUSTOM_TILTSENSING_DEMO) || (defined CUSTOM_GESTURERECOGNITION_DEMO) || \
     (defined CUSTOM_CARRYPOSITION_DEMO) || (defined CUSTOM_ECOMPASS_DEMO) || \
     (defined CUSTOM_DYNAMICINCLINOMETER_DEMO) || (defined CUSTOM_ACTIVITYRECOGNITION_DEMO) || \
     (defined CUSTOM_ACTIVITYRECOGNITIONWRIST_DEMO) || (defined CUSTOM_FITNESSACTIVITIES_DEMO) || \
     (defined CUSTOM_PEDOMETERWRIST_DEMO) || (defined CUSTOM_POSEESTIMATION_DEMO) || \
     (defined CUSTOM_STANDINGSITTINGDESK_DEMO))
/**
  * @brief  Get accelerometer sensor orientation
  * @param  Orientation Pointer to sensor orientation
  * @retval None
  */
void BSP_SENSOR_ACC_GetOrientation(char *Orientation)
{
#if (defined BSP_MOTION_SENSORS || defined BSP_HYBRID_SENSORS)
#ifdef CUSTOM_ACC_INSTANCE_0
  Orientation[0] = 's';
  Orientation[1] = 'e';
  Orientation[2] = 'u';
#endif /* CUSTOM_ACC_INSTANCE_0 */
#endif /* defined BSP_MOTION_SENSORS || defined BSP_HYBRID_SENSORS */
}
#endif /* defined Many templates */

#if ((defined CUSTOM_ALGOBUILDER_FW_TEMPLATE) || (defined CUSTOM_DATALOGFUSION_DEMO) || \
     (defined CUSTOM_DYNAMICINCLINOMETER_DEMO) || (defined CUSTOM_FITNESSACTIVITIES_DEMO))
/**
  * @brief  Get gyroscope sensor orientation
  * @param  Orientation Pointer to sensor orientation
  * @retval None
  */
void BSP_SENSOR_GYR_GetOrientation(char *Orientation)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_GYR_INSTANCE_0
  Orientation[0] = 's';
  Orientation[1] = 'e';
  Orientation[2] = 'u';
#endif /* CUSTOM_GYR_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}
#endif /* defined Many templates */

#if ((defined CUSTOM_ALGOBUILDER_FW_TEMPLATE) || (defined CUSTOM_DATALOGFUSION_DEMO) || (defined CUSTOM_ECOMPASS_DEMO))
/**
  * @brief  Get magnetometer sensor orientation
  * @param  Orientation Pointer to sensor orientation
  * @retval None
  */
void BSP_SENSOR_MAG_GetOrientation(char *Orientation)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_MAG_INSTANCE_0
  Orientation[0] = 'n';
  Orientation[1] = 'e';
  Orientation[2] = 'u';
#endif /* CUSTOM_MAG_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}
#endif /* defined Many templates */

#if (defined CUSTOM_ALGOBUILDER_FW_TEMPLATE)
/**
  * @brief  Set DRDY interrupt mode for accelerometer
  * @param  Mode Mode to be set (1 means pulsed mode otherwise latched mode)
  * @retval None
  */
void BSP_SENSOR_ACC_SetDRDYMode(uint8_t Mode)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_ACC_INSTANCE_0
  /*
    Example:
    if (Mode == 1)
    {
      (void)CUSTOM_MOTION_SENSOR_DRDY_Set_Mode(CUSTOM_ACC_INSTANCE_0, DRDY_PULSED);
    }
    else
    {
      (void)CUSTOM_MOTION_SENSOR_DRDY_Set_Mode(CUSTOM_ACC_INSTANCE_0, DRDY_LATCHED);
    }
  */
#endif /* CUSTOM_ACC_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Set DRDY interrupt mode for gyroscope
  * @param  Mode Mode to be set (1 means pulsed mode otherwise latched mode)
  * @retval None
  */
void BSP_SENSOR_GYR_SetDRDYMode(uint8_t Mode)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_GYR_INSTANCE_0
  /*
    Example:
    if (Mode == 1)
    {
      (void)CUSTOM_MOTION_SENSOR_DRDY_Set_Mode(CUSTOM_GYR_INSTANCE_0, DRDY_PULSED);
    }
    else
    {
      (void)CUSTOM_MOTION_SENSOR_DRDY_Set_Mode(CUSTOM_GYR_INSTANCE_0, DRDY_LATCHED);
    }
  */
#endif /* CUSTOM_GYR_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Enables/Disables DRDY signal from accelerometer
  * @param  Enable Define if DRDY signal is enabled or disabled
  * @retval None
  */
void BSP_SENSOR_ACC_SetDRDYInt(uint8_t Enable)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_ACC_INSTANCE_0
  /*
    Example:
    uint8_t reg = 0;

    (void)CUSTOM_MOTION_SENSOR_Read_Register(CUSTOM_ACC_INSTANCE_0, INT1_CTRL, &reg);

    if (Enable == 1)
    {
      reg = reg | 0x01;
    }
    else
    {
      reg = reg & ~0x01;
    }

    (void)CUSTOM_MOTION_SENSOR_Write_Register(CUSTOM_ACC_INSTANCE_0, INT1_CTRL, reg);
  */
#endif /* CUSTOM_ACC_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Enables/Disables DRDY signal from gyroscope
  * @param  Enable Define if DRDY signal is enabled or disabled
  * @retval None
  */
void BSP_SENSOR_GYR_SetDRDYInt(uint8_t Enable)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_GYR_INSTANCE_0
  /*
    Example:
    uint8_t reg = 0;

    (void)CUSTOM_MOTION_SENSOR_Read_Register(CUSTOM_GYR_INSTANCE_0, INT1_CTRL, &reg);

    if (Enable == 1)
    {
      reg = reg | 0x02;
    }
    else
    {
      reg = reg & ~0x02;
    }

    (void)CUSTOM_MOTION_SENSOR_Write_Register(CUSTOM_GYR_INSTANCE_0, INT1_CTRL, reg);
  */
#endif /* CUSTOM_GYR_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Reads data from FSM
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_ACC_GYR_Read_FSM_Data(uint8_t *Data)
{
#if (defined BSP_MOTION_SENSORS)
#if (defined(CUSTOM_ACC_INSTANCE_0) || defined (CUSTOM_GYR_INSTANCE_0))
  /*
    Example for LSM6DSOX:
    (void)CUSTOM_MOTION_SENSOR_Write_Register(LSM6DSOX_0, LSM6DSOX_FUNC_CFG_ACCESS, 0x80);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS1, &Data[0]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS2, &Data[1]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS3, &Data[2]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS4, &Data[3]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS5, &Data[4]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS6, &Data[5]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS7, &Data[6]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS8, &Data[7]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS9, &Data[8]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS10, &Data[9]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS11, &Data[10]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS12, &Data[11]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS13, &Data[12]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS14, &Data[13]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS15, &Data[14]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_FSM_OUTS16, &Data[15]);
    (void)CUSTOM_MOTION_SENSOR_Write_Register(LSM6DSOX_0, LSM6DSOX_FUNC_CFG_ACCESS, 0x00);
  */
#endif /* defined(CUSTOM_ACC_INSTANCE_0) || defined (CUSTOM_GYR_INSTANCE_0 */
#endif /* BSP_MOTION_SENSORS */
}

/**
  * @brief  Reads data from MLC
  * @param  Data pointer where the value is written to
  * @retval None
  */
void BSP_ACC_GYR_Read_MLC_Data(uint8_t *Data)
{
#if (defined BSP_MOTION_SENSORS)
#if (defined(CUSTOM_ACC_INSTANCE_0) || defined (CUSTOM_GYR_INSTANCE_0))
  /*
    Example for LSM6DSOX:
    (void)CUSTOM_MOTION_SENSOR_Write_Register(LSM6DSOX_0, LSM6DSOX_FUNC_CFG_ACCESS, 0x80);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC0_SRC, &Data[0]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC1_SRC, &Data[1]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC2_SRC, &Data[2]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC3_SRC, &Data[3]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC4_SRC, &Data[4]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC5_SRC, &Data[5]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC6_SRC, &Data[6]);
    (void)CUSTOM_MOTION_SENSOR_Read_Register(LSM6DSOX_0, LSM6DSOX_MLC7_SRC, &Data[7]);
    (void)CUSTOM_MOTION_SENSOR_Write_Register(LSM6DSOX_0, LSM6DSOX_FUNC_CFG_ACCESS, 0x00);
  */
#endif /* defined(CUSTOM_ACC_INSTANCE_0) || defined (CUSTOM_GYR_INSTANCE_0) */
#endif /* BSP_MOTION_SENSORS */
}
#endif /* CUSTOM_ALGOBUILDER_FW_TEMPLATE */

#if ((defined PRESENCEDETECTION_STHS34PF80_DEMO) || (defined APPROACHLEAVE_STHS34PF80_DEMO))
/**
  * @brief  Get the TObjRaw value from infrared temperature sensor
  * @param  Value pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_GetTObjRaw(int16_t *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Get_TObjRaw(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set the AvgTmos value to infrared temperature sensor
  * @param  Value the value to be written to
  * @retval None
  */
void BSP_SENSOR_TEMP_SetAvgTmos(uint16_t Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Set_AvgTmos(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* BSP_ENV_SENSORS */
#endif /* CUSTOM_TEMP_INSTANCE_0 */
}
#endif /* PRESENCEDETECTION_STHS34PF80_DEMO || APPROACHLEAVE_STHS34PF80_DEMO */

#if (defined PRESENCEDETECTION_STHS34PF80_DEMO)
/**
  * @brief  Get the TAmbRaw value from infrared temperature sensor
  * @param  Value pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_GetTAmbRaw(int16_t *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Get_TAmbRaw(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get the AvgTmos value from infrared temperature sensor
  * @param  Value pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_GetAvgTmos(uint16_t *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Get_AvgTmos(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get the AvgT value from infrared temperature sensor
  * @param  Value pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_GetAvgT(uint8_t *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Get_AvgT(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get the GainFactor value from infrared temperature sensor
  * @param  Value pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_GetGainFactor(uint8_t *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Get_GainFactor(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Get the Sensitivity value from infrared temperature sensor
  * @param  Value pointer where the value is written to
  * @retval None
  */
void BSP_SENSOR_TEMP_GetSensitivity(uint16_t *Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_TEMP_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Get_Sensitivity(CUSTOM_TEMP_INSTANCE_0, Value);
#endif /* CUSTOM_TEMP_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}
#endif /* PRESENCEDETECTION_STHS34PF80_DEMO */

#if (defined AIRQUALITY_SGP40_DEMO)
/**
  * @brief  Set the humidity value in gas sensor
  * @param  Value value to be set
  * @retval None
  */
void BSP_SENSOR_Gas_Set_Humidity(float Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_GAS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Set_Humidity(CUSTOM_GAS_INSTANCE_0, Value);
#endif /* CUSTOM_GAS_INSTANCE_0 */
#endif /* BSP_ENV_SENSORS */
}

/**
  * @brief  Set the temperature value in gas sensor
  * @param  Value value to be set
  * @retval None
  */
void BSP_SENSOR_Gas_Set_Temperature(float Value)
{
#if (defined BSP_ENV_SENSORS)
#ifdef CUSTOM_GAS_INSTANCE_0
  (void)CUSTOM_ENV_SENSOR_Set_Temperature(CUSTOM_GAS_INSTANCE_0, Value);
#endif /* BSP_ENV_SENSORS */
#endif /* CUSTOM_GAS_INSTANCE_0 */
}
#endif /* AIRQUALITY_SGP40_DEMO */

#if (defined FUSIONMULTIIMULITE_2XASM330LHB_DEMO)
/**
  * @brief  Get accelerometer sensor orientation
  * @param  AccInstance Accelerometer instance index
  * @param  Orientation Pointer to sensor orientation
  * @retval None
  */
void BSP_SENSOR_ACC_GetOrientation(uint8_t AccInstance, char *Orientation)
{
  uint32_t instance = BSP_SENSOR_ACC_GetInstance(AccInstance);

#if (defined BSP_MOTION_SENSORS)
  switch (instance)
  {
    case CUSTOM_ACC_INSTANCE_0:
      Orientation[0] = 's';
      Orientation[1] = 'e';
      Orientation[2] = 'u';
      break;

    case CUSTOM_ACC_INSTANCE_1:
      Orientation[0] = 'e';
      Orientation[1] = 's';
      Orientation[2] = 'd';
      break;

    default:
      break;
  }
#endif /* defined BSP_MOTION_SENSORS */
}

/**
  * @brief  Get gyroscope sensor orientation
  * @param  GyrInstance Gyroscope instance index
  * @param  Orientation Pointer to sensor orientation
  * @retval None
  */
void BSP_SENSOR_GYR_GetOrientation(uint8_t GyrInstance, char *Orientation)
{
  uint32_t instance = BSP_SENSOR_GYR_GetInstance(GyrInstance);

#if (defined BSP_MOTION_SENSORS)
  switch (instance)
  {
    case CUSTOM_GYR_INSTANCE_0:
      Orientation[0] = 's';
      Orientation[1] = 'e';
      Orientation[2] = 'u';
      break;

    case CUSTOM_GYR_INSTANCE_1:
      Orientation[0] = 'e';
      Orientation[1] = 's';
      Orientation[2] = 'd';
      break;

    default:
      break;
  }
#endif /* BSP_MOTION_SENSORS */
}
#endif /* FUSIONMULTIIMULITE_2XASM330LHB_DEMO */

#if ((defined ACTIVITYRECOHEARABLE_LSM6DSV16B_DEMO) || \
     (defined PEDOMETERHEARABLE_LSM6DSV16B_DEMO))
/**
  * @brief  Get accelerometer sensor orientation
  * @param  Orientation Pointer to sensor orientation
  * @retval None
  */
void BSP_SENSOR_ACC_GetOrientation(char *Orientation)
{
#if (defined BSP_MOTION_SENSORS)
#ifdef CUSTOM_ACC_INSTANCE_0
  Orientation[0] = 'n';
  Orientation[1] = 'd';
  Orientation[2] = 'w';
#endif /* CUSTOM_ACC_INSTANCE_0 */
#endif /* defined BSP_MOTION_SENSORS */
}
#endif /* <APPLICATION>HEARABLE_LSM6DSV16B_DEMO */
