/**
  ******************************************************************************
  * @file    lps27dewo.c
  * @author  MEMS Software Solutions Team
  * @brief   LPS27DEWO driver file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "lps27dewo.h"

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup Component Component
  * @{
  */

/** @defgroup LPS27DEWO LPS27DEWO
  * @{
  */

/** @defgroup LPS27DEWO_Exported_Variables LPS27DEWO Exported Variables
  * @{
  */

LPS27DEWO_CommonDrv_t LPS27DEWO_COMMON_Driver =
{
  LPS27DEWO_Init,
  LPS27DEWO_DeInit,
  LPS27DEWO_ReadID,
  LPS27DEWO_GetCapabilities,
};

LPS27DEWO_PRESS_Drv_t LPS27DEWO_PRESS_Driver =
{
  LPS27DEWO_PRESS_Enable,
  LPS27DEWO_PRESS_Disable,
  LPS27DEWO_PRESS_GetOutputDataRate,
  LPS27DEWO_PRESS_SetOutputDataRate,
  LPS27DEWO_PRESS_GetPressure,
};

LPS27DEWO_TEMP_Drv_t LPS27DEWO_TEMP_Driver =
{
  LPS27DEWO_TEMP_Enable,
  LPS27DEWO_TEMP_Disable,
  LPS27DEWO_TEMP_GetOutputDataRate,
  LPS27DEWO_TEMP_SetOutputDataRate,
  LPS27DEWO_TEMP_GetTemperature,
};

/**
  * @}
  */

/** @defgroup LPS27DEWO_Private_Function_Prototypes LPS27DEWO Private Function Prototypes
  * @{
  */

static int32_t ReadRegWrap(void *Handle, uint8_t Reg, uint8_t *pData, uint16_t Length);
static int32_t WriteRegWrap(void *Handle, uint8_t Reg, uint8_t *pData, uint16_t Length);
static int32_t LPS27DEWO_GetOutputDataRate(LPS27DEWO_Object_t *pObj, float_t *Odr);
static int32_t LPS27DEWO_SetOutputDataRate_When_Enabled(LPS27DEWO_Object_t *pObj, float_t Odr);
static int32_t LPS27DEWO_SetOutputDataRate_When_Disabled(LPS27DEWO_Object_t *pObj, float_t Odr);
static int32_t LPS27DEWO_Initialize(LPS27DEWO_Object_t *pObj);

/**
  * @}
  */

/** @defgroup LPS27DEWO_Exported_Functions LPS27DEWO Exported Functions
  * @{
  */

/**
  * @brief  Register Component Bus IO operations
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_RegisterBusIO(LPS27DEWO_Object_t *pObj, LPS27DEWO_IO_t *pIO)
{
  int32_t ret = LPS27DEWO_OK;

  if (pObj == NULL)
  {
    ret = LPS27DEWO_ERROR;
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
    pObj->Ctx.priv_data = &pObj->comp;

    if (pObj->IO.Init == NULL)
    {
      ret = LPS27DEWO_ERROR;
    }
    else if (pObj->IO.Init() != LPS27DEWO_OK)
    {
      ret = LPS27DEWO_ERROR;
    }
    else
    {
      /* Do nothing */
    }
  }

  return ret;
}

/**
  * @brief  Initialize the LPS27DEWO sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Init(LPS27DEWO_Object_t *pObj)
{
  if (pObj->is_initialized == 0U)
  {
    if (LPS27DEWO_Initialize(pObj) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }
  }

  pObj->is_initialized = 1U;

  return LPS27DEWO_OK;
}

/**
  * @brief  Deinitialize the LPS27DEWO sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_DeInit(LPS27DEWO_Object_t *pObj)
{
  if (pObj->is_initialized == 1U)
  {
    if (LPS27DEWO_PRESS_Disable(pObj) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }

    if (LPS27DEWO_TEMP_Disable(pObj) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }
  }

  pObj->is_initialized = 0;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get WHO_AM_I value
  * @param  pObj the device pObj
  * @param  Id the WHO_AM_I value
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_ReadID(LPS27DEWO_Object_t *pObj, uint8_t *Id)
{
  lps27dewo_id_t val;
  if (lps27dewo_id_get(&(pObj->Ctx), &val) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Id = val.whoami;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get LPS27DEWO sensor capabilities
  * @param  pObj Component object pointer
  * @param  Capabilities pointer to LPS27DEWO sensor capabilities
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_GetCapabilities(LPS27DEWO_Object_t *pObj, LPS27DEWO_Capabilities_t *Capabilities)
{
  /* Prevent unused argument(s) compilation warning */
  (void)(pObj);

  Capabilities->Humidity    = 0;
  Capabilities->Pressure    = 1;
  Capabilities->Temperature = 1;
  Capabilities->Gas         = 0;
  Capabilities->LowPower    = 0;
  Capabilities->HumMaxOdr   = 0.0f;
  Capabilities->TempMaxOdr  = 200.0f;
  Capabilities->PressMaxOdr = 200.0f;
  Capabilities->GasMaxOdr   = 0.0f;
  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO initialization status
  * @param  pObj the device pObj
  * @param  Status 1 if initialized, 0 otherwise
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Get_Init_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status)
{
  if (pObj == NULL)
  {
    return LPS27DEWO_ERROR;
  }

  *Status = pObj->is_initialized;

  return LPS27DEWO_OK;
}

/**
  * @brief  Enable the LPS27DEWO pressure sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_Enable(LPS27DEWO_Object_t *pObj)
{
  /* Check if the component is already enabled */
  if (pObj->press_is_enabled == 1U)
  {
    return LPS27DEWO_OK;
  }

  /* Output data rate selection. */
  if (lps27dewo_mode_set(&(pObj->Ctx), &pObj->last_odr) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  pObj->press_is_enabled = 1;

  return LPS27DEWO_OK;
}

/**
  * @brief  Disable the LPS27DEWO pressure sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_Disable(LPS27DEWO_Object_t *pObj)
{
  /* Check if the component is already disabled */
  if (pObj->press_is_enabled == 0U)
  {
    return LPS27DEWO_OK;
  }

  /* Check if the LPS27DEWO temperature sensor is still enable. */
  /* If yes, skip the disable function, if not call disable function */
  if (pObj->temp_is_enabled == 0U)
  {
    lps27dewo_md_t val;

    /* Get current output data rate. */
    if (lps27dewo_mode_get(&(pObj->Ctx), &val) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }

    (void)memcpy(&pObj->last_odr, &val, sizeof(lps27dewo_md_t));

    val.odr = LPS27DEWO_ONE_SHOT;

    /* Output data rate selection - power down. */
    if (lps27dewo_mode_set(&(pObj->Ctx), &val) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }
  }

  pObj->press_is_enabled = 0;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO pressure sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr pointer where the output data rate is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_GetOutputDataRate(LPS27DEWO_Object_t *pObj, float_t *Odr)
{
  return LPS27DEWO_GetOutputDataRate(pObj, Odr);
}

/**
  * @brief  Set the LPS27DEWO pressure sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr the output data rate value to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_SetOutputDataRate(LPS27DEWO_Object_t *pObj, float_t Odr)
{
  /* Check if the component is enabled */
  if (pObj->press_is_enabled == 1U)
  {
    return LPS27DEWO_SetOutputDataRate_When_Enabled(pObj, Odr);
  }
  else
  {
    return LPS27DEWO_SetOutputDataRate_When_Disabled(pObj, Odr);
  }
}

/**
  * @brief  Get the LPS27DEWO pressure value
  * @param  pObj the device pObj
  * @param  Value pointer where the pressure value is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_GetPressure(LPS27DEWO_Object_t *pObj, float_t *Value)
{
  lps27dewo_md_t md;
  lps27dewo_data_t data;

  if (lps27dewo_mode_get(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  if (lps27dewo_data_get(&(pObj->Ctx), &md, &data) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Value = data.pressure.hpa;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO raw pressure value
  * @param  pObj the device pObj
  * @param  Value pointer where the pressure value is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_GetValueRaw(LPS27DEWO_Object_t *pObj, int32_t *Value)
{
  lps27dewo_axis1bit32_t data_raw_pressure;

  (void)memset(data_raw_pressure.u8bit, 0x00, sizeof(int32_t));
  if (lps27dewo_pressure_raw_get(&(pObj->Ctx), (uint32_t *)&data_raw_pressure.i32bit) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Value = data_raw_pressure.i32bit;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO pressure data ready bit value
  * @param  pObj the device pObj
  * @param  Status the status of data ready bit
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_PRESS_Get_DRDY_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status)
{
  lps27dewo_status_t reg;

  if (lps27dewo_read_reg(&(pObj->Ctx), LPS27DEWO_STATUS, (uint8_t *) &reg, 1) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Status = reg.p_da;

  return LPS27DEWO_OK;
}

/**
  * @brief  Enable the LPS27DEWO temperature sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_Enable(LPS27DEWO_Object_t *pObj)
{
  /* Check if the component is already enabled */
  if (pObj->temp_is_enabled == 1U)
  {
    return LPS27DEWO_OK;
  }

  /* Output data rate selection. */
  if (lps27dewo_mode_set(&(pObj->Ctx), &pObj->last_odr) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  pObj->temp_is_enabled = 1;

  return LPS27DEWO_OK;
}

/**
  * @brief  Disable the LPS27DEWO temperature sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_Disable(LPS27DEWO_Object_t *pObj)
{
  /* Check if the component is already disabled */
  if (pObj->temp_is_enabled == 0U)
  {
    return LPS27DEWO_OK;
  }

  /* Check if the LPS27DEWO pressure sensor is still enable. */
  /* If yes, skip the disable function, if not call disable function */
  if (pObj->press_is_enabled == 0U)
  {
    lps27dewo_md_t val;

    /* Get current output data rate. */
    if (lps27dewo_mode_get(&(pObj->Ctx), &val) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }

    (void)memcpy(&pObj->last_odr, &val, sizeof(lps27dewo_md_t));

    val.odr = LPS27DEWO_ONE_SHOT;

    /* Output data rate selection - power down. */
    if (lps27dewo_mode_set(&(pObj->Ctx), &val) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }
  }

  pObj->temp_is_enabled = 0;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO temperature sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr pointer where the output data rate is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_GetOutputDataRate(LPS27DEWO_Object_t *pObj, float_t *Odr)
{
  return LPS27DEWO_GetOutputDataRate(pObj, Odr);
}

/**
  * @brief  Set the LPS27DEWO temperature sensor output data rate
  * @param  pObj the device pObj
  * @param  Odr the output data rate value to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_SetOutputDataRate(LPS27DEWO_Object_t *pObj, float_t Odr)
{
  /* Check if the component is enabled */
  if (pObj->temp_is_enabled == 1U)
  {
    return LPS27DEWO_SetOutputDataRate_When_Enabled(pObj, Odr);
  }
  else
  {
    return LPS27DEWO_SetOutputDataRate_When_Disabled(pObj, Odr);
  }
}

/**
  * @brief  Get the LPS27DEWO temperature value
  * @param  pObj the device pObj
  * @param  Value pointer where the temperature value is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_GetTemperature(LPS27DEWO_Object_t *pObj, float_t *Value)
{
  lps27dewo_md_t md;
  lps27dewo_data_t data;

  if (lps27dewo_mode_get(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  if (md.fs != LPS27DEWO_1260hPa)  /* NOTE: Currently only 1260 hPa full scale supported */
  {
    md.fs = LPS27DEWO_1260hPa;

    if (lps27dewo_mode_set(&(pObj->Ctx), &md) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }
  }

  if (lps27dewo_data_get(&(pObj->Ctx), &md, &data) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Value = data.heat.deg_c;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO raw temperature value
  * @param  pObj the device pObj
  * @param  Value pointer where the temperature value is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_GetValueRaw(LPS27DEWO_Object_t *pObj, int32_t *Value)
{
  lps27dewo_md_t md;
  lps27dewo_axis1bit16_t data_raw_temperature;

  if (lps27dewo_mode_get(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  if (md.fs != LPS27DEWO_1260hPa)  /* NOTE: Currently only 1260 hPa full scale supported */
  {
    md.fs = LPS27DEWO_1260hPa;

    if (lps27dewo_mode_set(&(pObj->Ctx), &md) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }
  }

  (void)memset(data_raw_temperature.u8bit, 0x00, sizeof(int16_t));
  if (lps27dewo_temperature_raw_get(&(pObj->Ctx), &data_raw_temperature.i16bit) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Value = (int32_t)(data_raw_temperature.i16bit);

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO temperature data ready bit value
  * @param  pObj the device pObj
  * @param  Status the status of data ready bit
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_TEMP_Get_DRDY_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status)
{
  lps27dewo_status_t reg;

  if (lps27dewo_read_reg(&(pObj->Ctx), LPS27DEWO_STATUS, (uint8_t *) &reg, 1) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  *Status = reg.t_da;

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO register value
  * @param  pObj the device pObj
  * @param  Reg address to be written
  * @param  Data value to be written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Read_Reg(LPS27DEWO_Object_t *pObj, uint8_t Reg, uint8_t *Data)
{
  if (lps27dewo_read_reg(&(pObj->Ctx), Reg, Data, 1) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Set the LPS27DEWO register value
  * @param  pObj the device pObj
  * @param  Reg address to be written
  * @param  Data value to be written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Write_Reg(LPS27DEWO_Object_t *pObj, uint8_t Reg, uint8_t Data)
{
  if (lps27dewo_write_reg(&(pObj->Ctx), Reg, &Data, 1) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @}
  */

/** @defgroup LPS27DEWO_Private_Functions LPS27DEWO Private Functions
  * @{
  */

/**
  * @brief  Get output data rate
  * @param  pObj the device pObj
  * @param  Odr the output data rate value
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t LPS27DEWO_GetOutputDataRate(LPS27DEWO_Object_t *pObj, float_t *Odr)
{
  int32_t ret = LPS27DEWO_OK;
  lps27dewo_md_t val;

  if (lps27dewo_mode_get(&(pObj->Ctx), &val) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  switch (val.odr)
  {
    case LPS27DEWO_ONE_SHOT:
      *Odr = 0.0f;
      break;

    case LPS27DEWO_1Hz:
      *Odr = 1.0f;
      break;

    case LPS27DEWO_4Hz:
      *Odr = 4.0f;
      break;

    case LPS27DEWO_10Hz:
      *Odr = 10.0f;
      break;

    case LPS27DEWO_25Hz:
      *Odr = 25.0f;
      break;

    case LPS27DEWO_50Hz:
      *Odr = 50.0f;
      break;

    case LPS27DEWO_75Hz:
      *Odr = 75.0f;
      break;

    case LPS27DEWO_100Hz:
      *Odr = 100.0f;
      break;

    case LPS27DEWO_200Hz:
      *Odr = 200.0f;
      break;

    default:
      ret = LPS27DEWO_ERROR;
      break;
  }

  return ret;
}

/**
  * @brief  Set output data rate
  * @param  pObj the device pObj
  * @param  Odr the output data rate value to be set
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t LPS27DEWO_SetOutputDataRate_When_Enabled(LPS27DEWO_Object_t *pObj, float_t Odr)
{
  lps27dewo_md_t new_val;

  if (lps27dewo_mode_get(&(pObj->Ctx), &new_val) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  new_val.odr = (Odr <=   1.0f) ? LPS27DEWO_1Hz
                : (Odr <=   4.0f) ? LPS27DEWO_4Hz
                : (Odr <=  10.0f) ? LPS27DEWO_10Hz
                : (Odr <=  25.0f) ? LPS27DEWO_25Hz
                : (Odr <=  50.0f) ? LPS27DEWO_50Hz
                : (Odr <=  75.0f) ? LPS27DEWO_75Hz
                : (Odr <= 100.0f) ? LPS27DEWO_100Hz
                :                   LPS27DEWO_200Hz;

  if (lps27dewo_mode_set(&(pObj->Ctx), &new_val) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  if (lps27dewo_mode_get(&(pObj->Ctx), &pObj->last_odr) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Set output data rate when disabled
  * @param  pObj the device pObj
  * @param  Odr the output data rate value to be set
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t LPS27DEWO_SetOutputDataRate_When_Disabled(LPS27DEWO_Object_t *pObj, float_t Odr)
{
  pObj->last_odr.odr = (Odr <=   1.0f) ? LPS27DEWO_1Hz
                       : (Odr <=   4.0f) ? LPS27DEWO_4Hz
                       : (Odr <=  10.0f) ? LPS27DEWO_10Hz
                       : (Odr <=  25.0f) ? LPS27DEWO_25Hz
                       : (Odr <=  50.0f) ? LPS27DEWO_50Hz
                       : (Odr <=  75.0f) ? LPS27DEWO_75Hz
                       : (Odr <= 100.0f) ? LPS27DEWO_100Hz
                       :                   LPS27DEWO_200Hz;

  return LPS27DEWO_OK;
}

/**
  * @brief  Initialize the LPS27DEWO sensor
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
static int32_t LPS27DEWO_Initialize(LPS27DEWO_Object_t *pObj)
{
  lps27dewo_md_t md;
  lps27dewo_bus_mode_t bus_mode;

  /* Set bdu and if_inc recommended for driver usage */
  if (lps27dewo_init_set(&(pObj->Ctx), LPS27DEWO_DRV_RDY) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  /* Select bus interface */
  bus_mode.interface = LPS27DEWO_SEL_BY_HW;

  bus_mode.filter = LPS27DEWO_AUTO;
  if (lps27dewo_bus_mode_set(&(pObj->Ctx), &bus_mode) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  /* Set Output Data Rate in Power Down */
  md.odr = LPS27DEWO_ONE_SHOT;
  md.avg = LPS27DEWO_4_AVG;
  md.lpf = LPS27DEWO_LPF_ODR_DIV_4;

  /* Power down the device */
  if (lps27dewo_mode_set(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  if (lps27dewo_mode_get(&(pObj->Ctx), &pObj->last_odr) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  pObj->last_odr.odr = LPS27DEWO_25Hz;

  return LPS27DEWO_OK;
}

/**
  * @brief  Set the LPS27DEWO One Shot Mode
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Set_One_Shot(LPS27DEWO_Object_t *pObj)
{
  lps27dewo_md_t md;

  if (lps27dewo_mode_get(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  /* Start One Shot Measurement */
  if (lps27dewo_trigger_sw(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Get the LPS27DEWO One Shot Status
  * @param  pObj the device pObj
  * @param  Status pointer to the one shot status (1 means measurements available, 0 means measurements not available yet)
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Get_One_Shot_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status)
{
  uint8_t p_da;
  uint8_t t_da;

  /* Get DataReady for pressure */
  if (LPS27DEWO_PRESS_Get_DRDY_Status(pObj, &p_da) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  /* Get DataReady for temperature */
  if (LPS27DEWO_TEMP_Get_DRDY_Status(pObj, &t_da) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  if ((p_da != 0U) && (t_da != 0U))
  {
    *Status = 1;
  }
  else
  {
    *Status = 0;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Enable LPS27DEWO DRDY interrupt mode
  * @param  pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Enable_DRDY_Interrupt(LPS27DEWO_Object_t *pObj)
{
  lps27dewo_ctrl_reg4_t ctrl_reg4;

  /* Enable Interrupt DRDY on INT1 */
  if (lps27dewo_read_reg(&(pObj->Ctx), LPS27DEWO_CTRL_REG4, (uint8_t *)&ctrl_reg4, 1) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }
  ctrl_reg4.drdy = 1;
  if (lps27dewo_write_reg(&(pObj->Ctx), LPS27DEWO_CTRL_REG4, (uint8_t *)&ctrl_reg4, 1) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Set the LPS27DEWO averaging selection
  * @param  pObj the device pObj
  * @param  avg averaging selection to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Set_AVG(LPS27DEWO_Object_t *pObj, uint8_t avg)
{
  lps27dewo_md_t md;

  if (avg > 7U)
  {
    return LPS27DEWO_ERROR;
  }

  if (lps27dewo_mode_get(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  switch (avg)
  {
    default:
    case 0:
      md.avg = LPS27DEWO_4_AVG;
      break;
    case 1:
      md.avg = LPS27DEWO_8_AVG;
      break;
    case 2:
      md.avg = LPS27DEWO_16_AVG;
      break;
    case 3:
      md.avg = LPS27DEWO_32_AVG;
      break;
    case 4:
      md.avg = LPS27DEWO_64_AVG;
      break;
    case 5:
      md.avg = LPS27DEWO_128_AVG;
      break;
    case 6:
      md.avg = LPS27DEWO_256_AVG;
      break;
    case 7:
      md.avg = LPS27DEWO_512_AVG;
      break;
  }

  if (lps27dewo_mode_set(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Set the LPS27DEWO low pass filter
  * @param  pObj the device pObj
  * @param  lpf low pass filter mode to be set
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Set_LPF(LPS27DEWO_Object_t *pObj, uint8_t lpf)
{
  lps27dewo_md_t md;

  if ((lpf != 0U) && (lpf != 1U) && (lpf != 3U))
  {
    return LPS27DEWO_ERROR;
  }

  if (lps27dewo_mode_get(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  switch (lpf)
  {
    default:
    case 0:
      md.lpf = LPS27DEWO_LPF_DISABLE;
      break;
    case 1:
      md.lpf = LPS27DEWO_LPF_ODR_DIV_4;
      break;
    case 3:
      md.lpf = LPS27DEWO_LPF_ODR_DIV_9;
      break;
  }

  if (lps27dewo_mode_set(&(pObj->Ctx), &md) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  return LPS27DEWO_OK;
}

/**
  * @brief  Reboot memory content. Reload the calibration parameters.
  * @note   BOOT bit is automatically cleared.
  * @param  Obj  the device Obj
  * @param  Timeout  max. expected reboot duration [ms]
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_Boot(void *Obj, uint32_t Timeout)
{
  LPS27DEWO_Object_t *pObj = Obj;

  lps27dewo_init_t value = LPS27DEWO_BOOT;

  if (lps27dewo_init_set(&(pObj->Ctx), value) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  const uint32_t time_step = 10U; /* [ms] */
  for (uint32_t i = 0; i < (Timeout / time_step); i++)
  {
    lps27dewo_stat_t status;

    pObj->Ctx.mdelay(time_step);

    if (lps27dewo_status_get(&(pObj->Ctx), &status) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }

    if (status.boot == 0U)
    {
      return LPS27DEWO_OK;
    }
  }

  return LPS27DEWO_ERROR;  /* Timeout */
}

/**
  * @brief  Software reset. Resets all control registers to their default value.
  * @note   SW_RESET bit is automatically cleared.
  * @param  Obj the device Obj
  * @param  Timeout  max. expected Software reset duration [ms]
  * @retval 0 in case of success, an error code otherwise
  */
int32_t LPS27DEWO_SW_Reset(void *Obj, uint32_t Timeout)
{
  LPS27DEWO_Object_t *pObj = Obj;

  lps27dewo_init_t value = LPS27DEWO_RESET;

  if (lps27dewo_init_set(&(pObj->Ctx), value) != LPS27DEWO_OK)
  {
    return LPS27DEWO_ERROR;
  }

  const uint32_t time_step = 10U; /* [ms] */
  for (uint32_t i = 0; i < (Timeout / time_step); i++)
  {
    lps27dewo_stat_t status;

    pObj->Ctx.mdelay(time_step);

    if (lps27dewo_status_get(&(pObj->Ctx), &status) != LPS27DEWO_OK)
    {
      return LPS27DEWO_ERROR;
    }

    if (status.sw_reset == 0U)
    {
      return LPS27DEWO_OK;
    }
  }

  return LPS27DEWO_ERROR;  /* Timeout */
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
  LPS27DEWO_Object_t *pObj = (LPS27DEWO_Object_t *)Handle;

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
  LPS27DEWO_Object_t *pObj = (LPS27DEWO_Object_t *)Handle;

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
