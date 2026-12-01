/**
  ******************************************************************************
  * @file    lps27dewo.h
  * @author  MEMS Software Solutions Team
  * @brief   LPS27DEWO header driver file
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef LPS27DEWO_H
#define LPS27DEWO_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "lps27dewo_reg.h"
#include <string.h>

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup Component Component
  * @{
  */

/** @addtogroup LPS27DEWO LPS27DEWO
  * @{
  */

/** @defgroup LPS27DEWO_Exported_Types LPS27DEWO Exported Types
  * @{
  */

typedef int32_t (*LPS27DEWO_Init_Func)(void);
typedef int32_t (*LPS27DEWO_DeInit_Func)(void);
typedef int32_t (*LPS27DEWO_GetTick_Func)(void);
typedef void    (*LPS27DEWO_Delay_Func)(uint32_t);
typedef int32_t (*LPS27DEWO_WriteReg_Func)(uint16_t, uint16_t, uint8_t *, uint16_t);
typedef int32_t (*LPS27DEWO_ReadReg_Func)(uint16_t, uint16_t, uint8_t *, uint16_t);

typedef struct
{
  LPS27DEWO_Init_Func          Init;
  LPS27DEWO_DeInit_Func        DeInit;
  uint32_t                   BusType; /*0 means I2C, 1 means I3C */
  uint8_t                    Address;
  LPS27DEWO_WriteReg_Func      WriteReg;
  LPS27DEWO_ReadReg_Func       ReadReg;
  LPS27DEWO_GetTick_Func       GetTick;
  LPS27DEWO_Delay_Func         Delay;
} LPS27DEWO_IO_t;

typedef struct
{
  LPS27DEWO_IO_t        IO;
  stmdev_ctx_t        Ctx;
  uint8_t             is_initialized;
  uint8_t             press_is_enabled;
  uint8_t             temp_is_enabled;
  lps27dewo_md_t        last_odr;
  lps27dewo_compensation_t comp;
} LPS27DEWO_Object_t;

typedef struct
{
  uint8_t Temperature;
  uint8_t Pressure;
  uint8_t Humidity;
  uint8_t Gas;
  uint8_t LowPower;
  float   HumMaxOdr;
  float   TempMaxOdr;
  float   PressMaxOdr;
  float   GasMaxOdr;
} LPS27DEWO_Capabilities_t;

typedef struct
{
  int32_t (*Init)(LPS27DEWO_Object_t *);
  int32_t (*DeInit)(LPS27DEWO_Object_t *);
  int32_t (*ReadID)(LPS27DEWO_Object_t *, uint8_t *);
  int32_t (*GetCapabilities)(LPS27DEWO_Object_t *, LPS27DEWO_Capabilities_t *);
} LPS27DEWO_CommonDrv_t;

typedef struct
{
  int32_t (*Enable)(LPS27DEWO_Object_t *);
  int32_t (*Disable)(LPS27DEWO_Object_t *);
  int32_t (*GetOutputDataRate)(LPS27DEWO_Object_t *, float *);
  int32_t (*SetOutputDataRate)(LPS27DEWO_Object_t *, float);
  int32_t (*GetTemperature)(LPS27DEWO_Object_t *, float *);
} LPS27DEWO_TEMP_Drv_t;

typedef struct
{
  int32_t (*Enable)(LPS27DEWO_Object_t *);
  int32_t (*Disable)(LPS27DEWO_Object_t *);
  int32_t (*GetOutputDataRate)(LPS27DEWO_Object_t *, float *);
  int32_t (*SetOutputDataRate)(LPS27DEWO_Object_t *, float);
  int32_t (*GetPressure)(LPS27DEWO_Object_t *, float *);
} LPS27DEWO_PRESS_Drv_t;

typedef union
{
  int16_t i16bit[3];
  uint8_t u8bit[6];
} lps27dewo_axis3bit16_t;

typedef union
{
  int16_t i16bit;
  uint8_t u8bit[2];
} lps27dewo_axis1bit16_t;

typedef union
{
  int32_t i32bit[3];
  uint8_t u8bit[12];
} lps27dewo_axis3bit32_t;

typedef union
{
  int32_t i32bit;
  uint8_t u8bit[4];
} lps27dewo_axis1bit32_t;

/**
  * @}
  */

/** @defgroup LPS27DEWO_Exported_Constants LPS27DEWO Exported Constants
  * @{
  */

#define LPS27DEWO_OK                0
#define LPS27DEWO_ERROR            -1

#define LPS27DEWO_I2C_BUS          0U
#define LPS27DEWO_I3C_BUS          1U

/**
  * @}
  */

/** @addtogroup LPS27DEWO_Exported_Functions LPS27DEWO Exported Functions
  * @{
  */

int32_t LPS27DEWO_RegisterBusIO(LPS27DEWO_Object_t *pObj, LPS27DEWO_IO_t *pIO);
int32_t LPS27DEWO_Init(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_DeInit(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_ReadID(LPS27DEWO_Object_t *pObj, uint8_t *Id);
int32_t LPS27DEWO_GetCapabilities(LPS27DEWO_Object_t *pObj, LPS27DEWO_Capabilities_t *Capabilities);
int32_t LPS27DEWO_Get_Init_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status);

int32_t LPS27DEWO_PRESS_Enable(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_PRESS_Disable(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_PRESS_GetOutputDataRate(LPS27DEWO_Object_t *pObj, float *Odr);
int32_t LPS27DEWO_PRESS_SetOutputDataRate(LPS27DEWO_Object_t *pObj, float Odr);
int32_t LPS27DEWO_PRESS_GetPressure(LPS27DEWO_Object_t *pObj, float *Value);
int32_t LPS27DEWO_PRESS_GetValueRaw(LPS27DEWO_Object_t *pObj, int32_t *Value);
int32_t LPS27DEWO_PRESS_Get_DRDY_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status);

int32_t LPS27DEWO_TEMP_Enable(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_TEMP_Disable(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_TEMP_GetOutputDataRate(LPS27DEWO_Object_t *pObj, float *Odr);
int32_t LPS27DEWO_TEMP_SetOutputDataRate(LPS27DEWO_Object_t *pObj, float Odr);
int32_t LPS27DEWO_TEMP_GetTemperature(LPS27DEWO_Object_t *pObj, float *Value);
int32_t LPS27DEWO_TEMP_GetValueRaw(LPS27DEWO_Object_t *pObj, int32_t *Value);
int32_t LPS27DEWO_TEMP_Get_DRDY_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status);

int32_t LPS27DEWO_Read_Reg(LPS27DEWO_Object_t *pObj, uint8_t reg, uint8_t *Data);
int32_t LPS27DEWO_Write_Reg(LPS27DEWO_Object_t *pObj, uint8_t reg, uint8_t Data);

int32_t LPS27DEWO_Set_One_Shot(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_Get_One_Shot_Status(LPS27DEWO_Object_t *pObj, uint8_t *Status);

int32_t LPS27DEWO_Enable_DRDY_Interrupt(LPS27DEWO_Object_t *pObj);
int32_t LPS27DEWO_Set_AVG(LPS27DEWO_Object_t *pObj, uint8_t avg);
int32_t LPS27DEWO_Set_LPF(LPS27DEWO_Object_t *pObj, uint8_t lpf);

int32_t LPS27DEWO_Boot(void *Obj, uint32_t Timeout);
int32_t LPS27DEWO_SW_Reset(void *Obj, uint32_t Timeout);

/**
  * @}
  */

/** @addtogroup LPS27DEWO_Exported_Variables LPS27DEWO Exported Variables
  * @{
  */
extern LPS27DEWO_CommonDrv_t LPS27DEWO_COMMON_Driver;
extern LPS27DEWO_PRESS_Drv_t LPS27DEWO_PRESS_Driver;
extern LPS27DEWO_TEMP_Drv_t LPS27DEWO_TEMP_Driver;

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
