/**
  ******************************************************************************
  * @file    asm330lhb.c
  * @author  MEMS Software Solutions Team
  * @brief   ASM330LHB driver file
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

/* Includes ------------------------------------------------------------------*/
#include "asm330lhb.h"

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup Component Component
  * @{
  */

/** @defgroup ASM330LHB ASM330LHB
  * @{
  */

/** @defgroup ASM330LHB_Exported_Variables ASM330LHB Exported Variables
  * @{
  */

ASM330LHB_CommonDrv_t ASM330LHB_COMMON_Driver =
{
  ASM330LHB_Init,
  ASM330LHB_DeInit,
  ASM330LHB_ReadID,
  ASM330LHB_GetCapabilities,
};

ASM330LHB_ACC_Drv_t ASM330LHB_ACC_Driver =
{
  ASM330LHB_ACC_Enable,
  ASM330LHB_ACC_Disable,
  ASM330LHB_ACC_GetSensitivity,
  ASM330LHB_ACC_GetOutputDataRate,
  ASM330LHB_ACC_SetOutputDataRate,
  ASM330LHB_ACC_GetFullScale,
  ASM330LHB_ACC_SetFullScale,
  ASM330LHB_ACC_GetAxes,
  ASM330LHB_ACC_GetAxesRaw,
};

ASM330LHB_GYRO_Drv_t ASM330LHB_GYRO_Driver =
{
  ASM330LHB_GYRO_Enable,
  ASM330LHB_GYRO_Disable,
  ASM330LHB_GYRO_GetSensitivity,
  ASM330LHB_GYRO_GetOutputDataRate,
  ASM330LHB_GYRO_SetOutputDataRate,
  ASM330LHB_GYRO_GetFullScale,
  ASM330LHB_GYRO_SetFullScale,
  ASM330LHB_GYRO_GetAxes,
  ASM330LHB_GYRO_GetAxesRaw,
};

/**
  * @}
  */

/** @defgroup ASM330LHB_Private_Function_Prototypes ASM330LHB Private Function Prototypes
  * @{
  */

static int32_t ReadRegWrap(void *Handle, uint8_t Reg, uint8_t *pData, uint16_t Length);
static int32_t WriteRegWrap(void *Handle, uint8_t Reg, uint8_t *pData, uint16_t Length);
static int32_t ASM330LHB_ACC_SetOutputDataRate_When_Enabled(ASM330LHB_Object_t *pObj, float_t Odr);
static int32_t ASM330LHB_ACC_SetOutputDataRate_When_Disabled(ASM330LHB_Object_t *pObj, float_t Odr);
static int32_t ASM330LHB_GYRO_SetOutputDataRate_When_Enabled(ASM330LHB_Object_t *pObj, float_t Odr);
static int32_t ASM330LHB_GYRO_SetOutputDataRate_When_Disabled(ASM330LHB_Object_t *pObj, float_t Odr);

/**
  * @}
  */

/** @defgroup ASM330LHB_Exported_Functions ASM330LHB Exported Functions
  * @{
  */

/**
  * @brief  Register Component Bus IO operations
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_RegisterBusIO(ASM330LHB_Object_t *pObj, ASM330LHB_IO_t *pIO)
{
  int32_t ret = ASM330LHB_OK;

  if (pObj == NULL)
  {
    ret = ASM330LHB_ERROR;
  }
  else
  {
    pObj->IO.Init      = pIO->Init;
    pObj->IO.DeInit    = pIO->DeInit;
    pObj->IO.BusType   = pIO->BusType;
    pObj->IO.Address   = pIO->Address;
    pObj->IO.WriteReg  = pIO->WriteReg;
    pObj->IO.ReadReg   = pIO->ReadReg;
    pObj->IO.GetTick   = pIO->GetTick;

    pObj->Ctx.read_reg  = ReadRegWrap;
    pObj->Ctx.write_reg = WriteRegWrap;
    pObj->Ctx.mdelay    = pIO->Delay;
    pObj->Ctx.handle    = pObj;

    if (pObj->IO.Init == NULL)
    {
      ret = ASM330LHB_ERROR;
    }
    else if (pObj->IO.Init() != ASM330LHB_OK)
    {
      ret = ASM330LHB_ERROR;
    }
    else
    {
      if (pObj->IO.BusType == ASM330LHB_SPI_3WIRES_BUS) /* SPI 3-Wires */
      {
        /* Enable the SPI 3-Wires support only the first time */
        if (pObj->is_initialized == 0U)
        {
          /* Enable SPI 3-Wires on the component */
          uint8_t data = 0x0C;

          if (ASM330LHB_Write_Reg(pObj, ASM330LHB_CTRL3_C, data) != ASM330LHB_OK)
          {
            ret = ASM330LHB_ERROR;
          }
        }
      }
    }
  }

  return ret;
}

/**
  * @brief  Initialize the ASM330LHB sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_Init(ASM330LHB_Object_t *pObj)
{
  if(pObj->IO.BusType != ASM330LHB_I3C_BUS)
  {
    /* Disable I3C */
    if (asm330lhb_i3c_disable_set(&(pObj->Ctx), ASM330LHB_I3C_DISABLE) != ASM330LHB_OK)
    {
      return ASM330LHB_ERROR;
    }
  }

  /* Enable register address automatically incremented during a multiple byte
  access with a serial interface. */
  if (asm330lhb_auto_increment_set(&(pObj->Ctx), PROPERTY_ENABLE) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Set main memory bank */
  if (ASM330LHB_Set_Mem_Bank(pObj, (uint8_t)ASM330LHB_USER_BANK) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Enable BDU */
  if (asm330lhb_block_data_update_set(&(pObj->Ctx), PROPERTY_ENABLE) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* FIFO mode selection */
  if (asm330lhb_fifo_mode_set(&(pObj->Ctx), ASM330LHB_BYPASS_MODE) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Select default output data rate. */
  pObj->acc_odr = ASM330LHB_XL_ODR_104Hz;

  /* Output data rate selection - power down. */
  if (asm330lhb_xl_data_rate_set(&(pObj->Ctx), ASM330LHB_XL_ODR_OFF) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Full scale selection. */
  if (asm330lhb_xl_full_scale_set(&(pObj->Ctx), ASM330LHB_2g) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Select default output data rate. */
  pObj->gyro_odr = ASM330LHB_GY_ODR_104Hz;

  /* Output data rate selection - power down. */
  if (asm330lhb_gy_data_rate_set(&(pObj->Ctx), ASM330LHB_GY_ODR_OFF) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Full scale selection. */
  if (asm330lhb_gy_full_scale_set(&(pObj->Ctx), ASM330LHB_2000dps) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  pObj->is_initialized = 1;

  return ASM330LHB_OK;
}

/**
  * @brief  Deinitialize the ASM330LHB sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_DeInit(ASM330LHB_Object_t *pObj)
{
  /* Disable the component */
  if (ASM330LHB_ACC_Disable(pObj) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  if (ASM330LHB_GYRO_Disable(pObj) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Reset output data rate. */
  pObj->acc_odr = ASM330LHB_XL_ODR_OFF;
  pObj->gyro_odr = ASM330LHB_GY_ODR_OFF;

  pObj->is_initialized = 0;

  return ASM330LHB_OK;
}

/**
  * @brief  Read component ID
  * @param  pObj the device pObj
  * @param  Id the WHO_AM_I value
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ReadID(ASM330LHB_Object_t *pObj, uint8_t *Id)
{
  if (asm330lhb_device_id_get(&(pObj->Ctx), Id) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Get ASM330LHB sensor capabilities
  * @param  pObj Component object pointer
  * @param  Capabilities pointer to ASM330LHB sensor capabilities
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GetCapabilities(ASM330LHB_Object_t *pObj, ASM330LHB_Capabilities_t *Capabilities)
{
  /* Prevent unused argument(s) compilation warning */
  (void)(pObj);

  Capabilities->Acc        = 1;
  Capabilities->Gyro       = 1;
  Capabilities->Magneto    = 0;
  Capabilities->LowPower   = 1;
  Capabilities->GyroMaxFS  = 4000;
  Capabilities->AccMaxFS   = 16;
  Capabilities->MagMaxFS   = 0;
  Capabilities->GyroMaxOdr = 1667.0f;
  Capabilities->AccMaxOdr  = 1667.0f;
  Capabilities->MagMaxOdr  = 0.0f;
  return ASM330LHB_OK;
}

/**
  * @brief  Enable the ASM330LHB accelerometer sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_Enable(ASM330LHB_Object_t *pObj)
{
  /* Check if the component is already enabled */
  if (pObj->acc_is_enabled == 1U)
  {
    return ASM330LHB_OK;
  }

  /* Output data rate selection. */
  if (asm330lhb_xl_data_rate_set(&(pObj->Ctx), pObj->acc_odr) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  pObj->acc_is_enabled = 1;

  return ASM330LHB_OK;
}

/**
  * @brief  Disable the ASM330LHB accelerometer sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_Disable(ASM330LHB_Object_t *pObj)
{
  /* Check if the component is already disabled */
  if (pObj->acc_is_enabled == 0U)
  {
    return ASM330LHB_OK;
  }

  /* Get current output data rate. */
  if (asm330lhb_xl_data_rate_get(&(pObj->Ctx), &pObj->acc_odr) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Output data rate selection - power down. */
  if (asm330lhb_xl_data_rate_set(&(pObj->Ctx), ASM330LHB_XL_ODR_OFF) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  pObj->acc_is_enabled = 0;

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB accelerometer sensor sensitivity
  * @param  pObj the device pObj
  * @param  Sensitivity pointer
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_GetSensitivity(ASM330LHB_Object_t *pObj, float_t *Sensitivity)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_fs_xl_t full_scale;

  /* Read actual full scale selection from sensor. */
  if (asm330lhb_xl_full_scale_get(&(pObj->Ctx), &full_scale) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Store the Sensitivity based on actual full scale. */
  switch (full_scale)
  {
    case ASM330LHB_2g:
      *Sensitivity = ASM330LHB_ACC_SENSITIVITY_FS_2G;
      break;

    case ASM330LHB_4g:
      *Sensitivity = ASM330LHB_ACC_SENSITIVITY_FS_4G;
      break;

    case ASM330LHB_8g:
      *Sensitivity = ASM330LHB_ACC_SENSITIVITY_FS_8G;
      break;

    case ASM330LHB_16g:
      *Sensitivity = ASM330LHB_ACC_SENSITIVITY_FS_16G;
      break;

    default:
      ret = ASM330LHB_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Get the ASM330LHB accelerometer sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr pointer where the output data rate is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_GetOutputDataRate(ASM330LHB_Object_t *pObj, float_t *Odr)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_odr_xl_t odr_low_level;

  /* Get current output data rate. */
  if (asm330lhb_xl_data_rate_get(&(pObj->Ctx), &odr_low_level) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  switch (odr_low_level)
  {
    case ASM330LHB_XL_ODR_OFF:
      *Odr = 0.0f;
      break;

    case ASM330LHB_XL_ODR_12Hz5:
      *Odr = 12.5f;
      break;

    case ASM330LHB_XL_ODR_26Hz:
      *Odr = 26.0f;
      break;

    case ASM330LHB_XL_ODR_52Hz:
      *Odr = 52.0f;
      break;

    case ASM330LHB_XL_ODR_104Hz:
      *Odr = 104.0f;
      break;

    case ASM330LHB_XL_ODR_208Hz:
      *Odr = 208.0f;
      break;

    case ASM330LHB_XL_ODR_417Hz:
      *Odr = 417.0f;
      break;

    case ASM330LHB_XL_ODR_833Hz:
      *Odr = 833.0f;
      break;

    case ASM330LHB_XL_ODR_1667Hz:
      *Odr = 1667.0f;
      break;

    default:
      ret = ASM330LHB_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Set the ASM330LHB accelerometer sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr the output data rate value to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_SetOutputDataRate(ASM330LHB_Object_t *pObj, float_t Odr)
{
  /* Check if the component is enabled */
  if (pObj->acc_is_enabled == 1U)
  {
    return ASM330LHB_ACC_SetOutputDataRate_When_Enabled(pObj, Odr);
  }
  else
  {
    return ASM330LHB_ACC_SetOutputDataRate_When_Disabled(pObj, Odr);
  }
}

/**
  * @brief  Get the ASM330LHB accelerometer sensor full scale
  * @param  pObj the device pObj
  * @param  FullScale pointer where the full scale is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_GetFullScale(ASM330LHB_Object_t *pObj, int32_t *FullScale)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_fs_xl_t fs_low_level;

  /* Read actual full scale selection from sensor. */
  if (asm330lhb_xl_full_scale_get(&(pObj->Ctx), &fs_low_level) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  switch (fs_low_level)
  {
    case ASM330LHB_2g:
      *FullScale =  2;
      break;

    case ASM330LHB_4g:
      *FullScale =  4;
      break;

    case ASM330LHB_8g:
      *FullScale =  8;
      break;

    case ASM330LHB_16g:  // TODO: Solve case: XL_FS_MODE = '1' -> ASM330LHB_2g
      *FullScale = 16;
      break;

    default:
      ret = ASM330LHB_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Set the ASM330LHB accelerometer sensor full scale
  * @param  pObj the device pObj
  * @param  FullScale the functional full scale to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_SetFullScale(ASM330LHB_Object_t *pObj, int32_t FullScale)
{
  asm330lhb_fs_xl_t new_fs;

  /* Seems like MISRA C-2012 rule 14.3a violation but only from single file static analysis point of view because
     the parameter passed to the function is not known at the moment of analysis */
  new_fs = (FullScale <= 2) ? ASM330LHB_2g
         : (FullScale <= 4) ? ASM330LHB_4g
         : (FullScale <= 8) ? ASM330LHB_8g
         :                    ASM330LHB_16g;

  if (asm330lhb_xl_full_scale_set(&(pObj->Ctx), new_fs) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB accelerometer sensor raw axes
  * @param  pObj the device pObj
  * @param  Value pointer where the raw values of the axes are written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_GetAxesRaw(ASM330LHB_Object_t *pObj, ASM330LHB_AxesRaw_t *Value)
{
  asm330lhb_axis3bit16_t data_raw;

  /* Read raw data values. */
  if (asm330lhb_acceleration_raw_get(&(pObj->Ctx), data_raw.i16bit) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Format the data. */
  Value->x = data_raw.i16bit[0];
  Value->y = data_raw.i16bit[1];
  Value->z = data_raw.i16bit[2];

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB accelerometer sensor axes
  * @param  pObj the device pObj
  * @param  Acceleration pointer where the values of the axes are written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_GetAxes(ASM330LHB_Object_t *pObj, ASM330LHB_Axes_t *Acceleration)
{
  asm330lhb_axis3bit16_t data_raw;
  float_t sensitivity = 0.0f;

  /* Read raw data values. */
  if (asm330lhb_acceleration_raw_get(&(pObj->Ctx), data_raw.i16bit) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Get ASM330LHB actual sensitivity. */
  if (ASM330LHB_ACC_GetSensitivity(pObj, &sensitivity) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Calculate the data. */
  Acceleration->x = (int32_t)((float_t)((float_t)data_raw.i16bit[0] * sensitivity));
  Acceleration->y = (int32_t)((float_t)((float_t)data_raw.i16bit[1] * sensitivity));
  Acceleration->z = (int32_t)((float_t)((float_t)data_raw.i16bit[2] * sensitivity));

  return ASM330LHB_OK;
}

/**
  * @brief  Enable the ASM330LHB gyroscope sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_Enable(ASM330LHB_Object_t *pObj)
{
  /* Check if the component is already enabled */
  if (pObj->gyro_is_enabled == 1U)
  {
    return ASM330LHB_OK;
  }

  /* Output data rate selection. */
  if (asm330lhb_gy_data_rate_set(&(pObj->Ctx), pObj->gyro_odr) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  pObj->gyro_is_enabled = 1;

  return ASM330LHB_OK;
}

/**
  * @brief  Disable the ASM330LHB gyroscope sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_Disable(ASM330LHB_Object_t *pObj)
{
  /* Check if the component is already disabled */
  if (pObj->gyro_is_enabled == 0U)
  {
    return ASM330LHB_OK;
  }

  /* Get current output data rate. */
  if (asm330lhb_gy_data_rate_get(&(pObj->Ctx), &pObj->gyro_odr) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Output data rate selection - power down. */
  if (asm330lhb_gy_data_rate_set(&(pObj->Ctx), ASM330LHB_GY_ODR_OFF) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  pObj->gyro_is_enabled = 0;

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB gyroscope sensor sensitivity
  * @param  pObj the device pObj
  * @param  Sensitivity pointer
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_GetSensitivity(ASM330LHB_Object_t *pObj, float_t *Sensitivity)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_fs_g_t full_scale;

  /* Read actual full scale selection from sensor. */
  if (asm330lhb_gy_full_scale_get(&(pObj->Ctx), &full_scale) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Store the sensitivity based on actual full scale. */
  switch (full_scale)
  {
    case ASM330LHB_125dps:
      *Sensitivity = ASM330LHB_GYRO_SENSITIVITY_FS_125DPS;
      break;

    case ASM330LHB_250dps:
      *Sensitivity = ASM330LHB_GYRO_SENSITIVITY_FS_250DPS;
      break;

    case ASM330LHB_500dps:
      *Sensitivity = ASM330LHB_GYRO_SENSITIVITY_FS_500DPS;
      break;

    case ASM330LHB_1000dps:
      *Sensitivity = ASM330LHB_GYRO_SENSITIVITY_FS_1000DPS;
      break;

    case ASM330LHB_2000dps:
      *Sensitivity = ASM330LHB_GYRO_SENSITIVITY_FS_2000DPS;
      break;

    case ASM330LHB_4000dps:
      *Sensitivity = ASM330LHB_GYRO_SENSITIVITY_FS_4000DPS;
      break;

    default:
      ret = ASM330LHB_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Get the ASM330LHB gyroscope sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr pointer where the output data rate is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_GetOutputDataRate(ASM330LHB_Object_t *pObj, float_t *Odr)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_odr_g_t odr_low_level;

  /* Get current output data rate. */
  if (asm330lhb_gy_data_rate_get(&(pObj->Ctx), &odr_low_level) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  switch (odr_low_level)
  {
    case ASM330LHB_GY_ODR_OFF:
      *Odr = 0.0f;
      break;

    case ASM330LHB_GY_ODR_12Hz5:
      *Odr = 12.5f;
      break;

    case ASM330LHB_GY_ODR_26Hz:
      *Odr = 26.0f;
      break;

    case ASM330LHB_GY_ODR_52Hz:
      *Odr = 52.0f;
      break;

    case ASM330LHB_GY_ODR_104Hz:
      *Odr = 104.0f;
      break;

    case ASM330LHB_GY_ODR_208Hz:
      *Odr = 208.0f;
      break;

    case ASM330LHB_GY_ODR_417Hz:
      *Odr = 417.0f;
      break;

    case ASM330LHB_GY_ODR_833Hz:
      *Odr = 833.0f;
      break;

    case ASM330LHB_GY_ODR_1667Hz:
      *Odr =  1667.0f;
      break;

    default:
      ret = ASM330LHB_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Set the ASM330LHB gyroscope sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr the output data rate value to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_SetOutputDataRate(ASM330LHB_Object_t *pObj, float_t Odr)
{
  /* Check if the component is enabled */
  if (pObj->gyro_is_enabled == 1U)
  {
    return ASM330LHB_GYRO_SetOutputDataRate_When_Enabled(pObj, Odr);
  }
  else
  {
    return ASM330LHB_GYRO_SetOutputDataRate_When_Disabled(pObj, Odr);
  }
}

/**
  * @brief  Get the ASM330LHB gyroscope sensor full scale
  * @param  pObj the device pObj
  * @param  FullScale pointer where the full scale is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_GetFullScale(ASM330LHB_Object_t *pObj, int32_t  *FullScale)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_fs_g_t fs_low_level;

  /* Read actual full scale selection from sensor. */
  if (asm330lhb_gy_full_scale_get(&(pObj->Ctx), &fs_low_level) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  switch (fs_low_level)
  {
    case ASM330LHB_125dps:
      *FullScale =  125;
      break;

    case ASM330LHB_250dps:
      *FullScale =  250;
      break;

    case ASM330LHB_500dps:
      *FullScale =  500;
      break;

    case ASM330LHB_1000dps:
      *FullScale = 1000;
      break;

    case ASM330LHB_2000dps:
      *FullScale = 2000;
      break;

    case ASM330LHB_4000dps:
      *FullScale = 4000;
      break;

    default:
      ret = ASM330LHB_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Set the ASM330LHB gyroscope sensor full scale
  * @param  pObj the device pObj
  * @param  FullScale the functional full scale to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_SetFullScale(ASM330LHB_Object_t *pObj, int32_t FullScale)
{
  asm330lhb_fs_g_t new_fs;

  new_fs = (FullScale <= 125)  ? ASM330LHB_125dps
         : (FullScale <= 250)  ? ASM330LHB_250dps
         : (FullScale <= 500)  ? ASM330LHB_500dps
         : (FullScale <= 1000) ? ASM330LHB_1000dps
         : (FullScale <= 2000) ? ASM330LHB_2000dps
         :                       ASM330LHB_4000dps;

  if (asm330lhb_gy_full_scale_set(&(pObj->Ctx), new_fs) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB gyroscope sensor raw axes
  * @param  pObj the device pObj
  * @param  Value pointer where the raw values of the axes are written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_GetAxesRaw(ASM330LHB_Object_t *pObj, ASM330LHB_AxesRaw_t *Value)
{
  asm330lhb_axis3bit16_t data_raw;

  /* Read raw data values. */
  if (asm330lhb_angular_rate_raw_get(&(pObj->Ctx), data_raw.i16bit) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Format the data. */
  Value->x = data_raw.i16bit[0];
  Value->y = data_raw.i16bit[1];
  Value->z = data_raw.i16bit[2];

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB gyroscope sensor axes
  * @param  pObj the device pObj
  * @param  AngularRate pointer where the values of the axes are written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_GetAxes(ASM330LHB_Object_t *pObj, ASM330LHB_Axes_t *AngularRate)
{
  asm330lhb_axis3bit16_t data_raw;
  float_t sensitivity = 0.0f;

  /* Read raw data values. */
  if (asm330lhb_angular_rate_raw_get(&(pObj->Ctx), data_raw.i16bit) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Get ASM330LHB actual sensitivity. */
  if (ASM330LHB_GYRO_GetSensitivity(pObj, &sensitivity) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  /* Calculate the data. */
  AngularRate->x = (int32_t)((float_t)((float_t)data_raw.i16bit[0] * sensitivity));
  AngularRate->y = (int32_t)((float_t)((float_t)data_raw.i16bit[1] * sensitivity));
  AngularRate->z = (int32_t)((float_t)((float_t)data_raw.i16bit[2] * sensitivity));

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB register value
  * @param  pObj the device pObj
  * @param  Reg address to be read
  * @param  Data pointer where the value is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_Read_Reg(ASM330LHB_Object_t *pObj, uint8_t Reg, uint8_t *Data)
{
  if (asm330lhb_read_reg(&(pObj->Ctx), Reg, Data, 1) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Set the ASM330LHB register value
  * @param  pObj the device pObj
  * @param  Reg address to be written
  * @param  Data value to be written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_Write_Reg(ASM330LHB_Object_t *pObj, uint8_t Reg, uint8_t Data)
{
  if (asm330lhb_write_reg(&(pObj->Ctx), Reg, &Data, 1) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB ACC data ready bit value
  * @param  pObj the device pObj
  * @param  Status the status of data ready bit
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_ACC_Get_DRDY_Status(ASM330LHB_Object_t *pObj, uint8_t *Status)
{
  if (asm330lhb_xl_flag_data_ready_get(&(pObj->Ctx), Status) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Get the ASM330LHB GYRO data ready bit value
  * @param  pObj the device pObj
  * @param  Status the status of data ready bit
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_GYRO_Get_DRDY_Status(ASM330LHB_Object_t *pObj, uint8_t *Status)
{
  if (asm330lhb_gy_flag_data_ready_get(&(pObj->Ctx), Status) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Set memory bank
  * @param  pObj the device pObj
  * @param  Val the value of memory bank in reg FUNC_CFG_ACCESS
  *         0 - ASM330LHB_USER_BANK, 1 - ASM330LHB_EMBEDDED_FUNC_BANK
  *
  * @retval 0 in case of success, an error code otherwise
  */
int32_t ASM330LHB_Set_Mem_Bank(ASM330LHB_Object_t *pObj, uint8_t Val)
{
  int32_t ret = ASM330LHB_OK;
  asm330lhb_reg_access_t reg;

  reg = (Val == 1U) ? ASM330LHB_EMBEDDED_FUNC_BANK
      :               ASM330LHB_USER_BANK;

  if (asm330lhb_mem_bank_set(&(pObj->Ctx), reg) != ASM330LHB_OK)
  {
    ret = ASM330LHB_ERROR;
  }

  return ret;
}

/**
  * @}
  */

/** @defgroup ASM330LHB_Private_Functions ASM330LHB Private Functions
  * @{
  */

/**
  * @brief  Set the ASM330LHB accelerometer sensor output data rate when enabled
  * @param  pObj the device pObj
  * @param  Odr the functional output data rate to be set
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t ASM330LHB_ACC_SetOutputDataRate_When_Enabled(ASM330LHB_Object_t *pObj, float_t Odr)
{
  asm330lhb_odr_xl_t new_odr;

  // TODO: Check case: ODR = 1.6Hz
  new_odr = (Odr <=   12.5f) ? ASM330LHB_XL_ODR_12Hz5
          : (Odr <=   26.0f) ? ASM330LHB_XL_ODR_26Hz
          : (Odr <=   52.0f) ? ASM330LHB_XL_ODR_52Hz
          : (Odr <=  104.0f) ? ASM330LHB_XL_ODR_104Hz
          : (Odr <=  208.0f) ? ASM330LHB_XL_ODR_208Hz
          : (Odr <=  417.0f) ? ASM330LHB_XL_ODR_417Hz
          : (Odr <=  833.0f) ? ASM330LHB_XL_ODR_833Hz
          :                    ASM330LHB_XL_ODR_1667Hz;

  /* Output data rate selection. */
  if (asm330lhb_xl_data_rate_set(&(pObj->Ctx), new_odr) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Set the ASM330LHB accelerometer sensor output data rate when disabled
  * @param  pObj the device pObj
  * @param  Odr the functional output data rate to be set
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t ASM330LHB_ACC_SetOutputDataRate_When_Disabled(ASM330LHB_Object_t *pObj, float_t Odr)
{
  // TODO: Check case: ODR = 1.6Hz
  pObj->acc_odr = (Odr <=   12.5f) ? ASM330LHB_XL_ODR_12Hz5
                : (Odr <=   26.0f) ? ASM330LHB_XL_ODR_26Hz
                : (Odr <=   52.0f) ? ASM330LHB_XL_ODR_52Hz
                : (Odr <=  104.0f) ? ASM330LHB_XL_ODR_104Hz
                : (Odr <=  208.0f) ? ASM330LHB_XL_ODR_208Hz
                : (Odr <=  417.0f) ? ASM330LHB_XL_ODR_417Hz
                : (Odr <=  833.0f) ? ASM330LHB_XL_ODR_833Hz
                :                    ASM330LHB_XL_ODR_1667Hz;

  return ASM330LHB_OK;
}

/**
  * @brief  Set the ASM330LHB gyroscope sensor output data rate when enabled
  * @param  pObj the device pObj
  * @param  Odr the functional output data rate to be set
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t ASM330LHB_GYRO_SetOutputDataRate_When_Enabled(ASM330LHB_Object_t *pObj, float_t Odr)
{
  asm330lhb_odr_g_t new_odr;

  new_odr = (Odr <=   12.5f) ? ASM330LHB_GY_ODR_12Hz5
          : (Odr <=   26.0f) ? ASM330LHB_GY_ODR_26Hz
          : (Odr <=   52.0f) ? ASM330LHB_GY_ODR_52Hz
          : (Odr <=  104.0f) ? ASM330LHB_GY_ODR_104Hz
          : (Odr <=  208.0f) ? ASM330LHB_GY_ODR_208Hz
          : (Odr <=  417.0f) ? ASM330LHB_GY_ODR_417Hz
          : (Odr <=  833.0f) ? ASM330LHB_GY_ODR_833Hz
          :                    ASM330LHB_GY_ODR_1667Hz;

  /* Output data rate selection. */
  if (asm330lhb_gy_data_rate_set(&(pObj->Ctx), new_odr) != ASM330LHB_OK)
  {
    return ASM330LHB_ERROR;
  }

  return ASM330LHB_OK;
}

/**
  * @brief  Set the ASM330LHB gyroscope sensor output data rate when disabled
  * @param  pObj the device pObj
  * @param  Odr the functional output data rate to be set
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t ASM330LHB_GYRO_SetOutputDataRate_When_Disabled(ASM330LHB_Object_t *pObj, float_t Odr)
{
  pObj->gyro_odr = (Odr <=   12.5f) ? ASM330LHB_GY_ODR_12Hz5
                 : (Odr <=   26.0f) ? ASM330LHB_GY_ODR_26Hz
                 : (Odr <=   52.0f) ? ASM330LHB_GY_ODR_52Hz
                 : (Odr <=  104.0f) ? ASM330LHB_GY_ODR_104Hz
                 : (Odr <=  208.0f) ? ASM330LHB_GY_ODR_208Hz
                 : (Odr <=  417.0f) ? ASM330LHB_GY_ODR_417Hz
                 : (Odr <=  833.0f) ? ASM330LHB_GY_ODR_833Hz
                 :                    ASM330LHB_GY_ODR_1667Hz;

  return ASM330LHB_OK;
}

/**
  * @brief  Wrap Read register component function to Bus IO function
  * @param  Handle the device handler
  * @param  Reg the register address
  * @param  pData the stored data pointer
  * @param  Length the length
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t ReadRegWrap(void *Handle, uint8_t Reg, uint8_t *pData, uint16_t Length)
{
  ASM330LHB_Object_t *pObj = (ASM330LHB_Object_t *)Handle;

  return pObj->IO.ReadReg(pObj->IO.Address, Reg, pData, Length);
}

/**
  * @brief  Wrap Write register component function to Bus IO function
  * @param  Handle the device handler
  * @param  Reg the register address
  * @param  pData the stored data pointer
  * @param  Length the length
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t WriteRegWrap(void *Handle, uint8_t Reg, uint8_t *pData, uint16_t Length)
{
  ASM330LHB_Object_t *pObj = (ASM330LHB_Object_t *)Handle;

  return pObj->IO.WriteReg(pObj->IO.Address, Reg, pData, Length);
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
