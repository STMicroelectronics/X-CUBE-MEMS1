/**
  ******************************************************************************
  * @file    asm330lhb.h
  * @author  MEMS Software Solutions Team
  * @brief   ASM330LHB header driver file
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
#ifndef ASM330LHB_H
#define ASM330LHB_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "asm330lhb_reg.h"
#include <string.h>

/** @addtogroup BSP BSP
  * @{
  */

/** @addtogroup Component Component
  * @{
  */

/** @addtogroup ASM330LHB ASM330LHB
  * @{
  */

/** @defgroup ASM330LHB_Exported_Types ASM330LHB Exported Types
  * @{
  */

typedef int32_t (*ASM330LHB_Init_Func)(void);
typedef int32_t (*ASM330LHB_DeInit_Func)(void);
typedef int32_t (*ASM330LHB_GetTick_Func)(void);
typedef void    (*ASM330LHB_Delay_Func)(uint32_t);
typedef int32_t (*ASM330LHB_WriteReg_Func)(uint16_t, uint16_t, uint8_t *, uint16_t);
typedef int32_t (*ASM330LHB_ReadReg_Func)(uint16_t, uint16_t, uint8_t *, uint16_t);

typedef enum
{
  ASM330LHB_INT1_PIN,
  ASM330LHB_INT2_PIN,
} ASM330LHB_SensorIntPin_t;

typedef struct
{
  ASM330LHB_Init_Func      Init;
  ASM330LHB_DeInit_Func    DeInit;
  uint32_t                 BusType; /*0 means I2C, 1 means SPI 4-Wires, 2 means SPI-3-Wires, 3 means I3C */
  uint8_t                  Address;
  ASM330LHB_WriteReg_Func  WriteReg;
  ASM330LHB_ReadReg_Func   ReadReg;
  ASM330LHB_GetTick_Func   GetTick;
  ASM330LHB_Delay_Func     Delay;
} ASM330LHB_IO_t;


typedef struct
{
  int16_t x;
  int16_t y;
  int16_t z;
} ASM330LHB_AxesRaw_t;

typedef struct
{
  int32_t x;
  int32_t y;
  int32_t z;
} ASM330LHB_Axes_t;

typedef struct
{
  unsigned int FreeFallStatus : 1;
  unsigned int TapStatus : 1;
  unsigned int DoubleTapStatus : 1;
  unsigned int WakeUpStatus : 1;
  unsigned int StepStatus : 1;
  unsigned int TiltStatus : 1;
  unsigned int D6DOrientationStatus : 1;
  unsigned int SleepStatus : 1;
} ASM330LHB_Event_Status_t;

typedef struct
{
  ASM330LHB_IO_t      IO;
  stmdev_ctx_t        Ctx;
  uint8_t             is_initialized;
  uint8_t             acc_is_enabled;
  uint8_t             gyro_is_enabled;
  asm330lhb_odr_xl_t  acc_odr;
  asm330lhb_odr_g_t   gyro_odr;
} ASM330LHB_Object_t;

typedef struct
{
  uint8_t   Acc;
  uint8_t   Gyro;
  uint8_t   Magneto;
  uint8_t   LowPower;
  uint32_t  GyroMaxFS;
  uint32_t  AccMaxFS;
  uint32_t  MagMaxFS;
  float     GyroMaxOdr;
  float     AccMaxOdr;
  float     MagMaxOdr;
} ASM330LHB_Capabilities_t;

typedef struct
{
  int32_t (*Init)(ASM330LHB_Object_t *);
  int32_t (*DeInit)(ASM330LHB_Object_t *);
  int32_t (*ReadID)(ASM330LHB_Object_t *, uint8_t *);
  int32_t (*GetCapabilities)(ASM330LHB_Object_t *, ASM330LHB_Capabilities_t *);
} ASM330LHB_CommonDrv_t;

typedef struct
{
  int32_t (*Enable)(ASM330LHB_Object_t *);
  int32_t (*Disable)(ASM330LHB_Object_t *);
  int32_t (*GetSensitivity)(ASM330LHB_Object_t *, float *);
  int32_t (*GetOutputDataRate)(ASM330LHB_Object_t *, float *);
  int32_t (*SetOutputDataRate)(ASM330LHB_Object_t *, float);
  int32_t (*GetFullScale)(ASM330LHB_Object_t *, int32_t *);
  int32_t (*SetFullScale)(ASM330LHB_Object_t *, int32_t);
  int32_t (*GetAxes)(ASM330LHB_Object_t *, ASM330LHB_Axes_t *);
  int32_t (*GetAxesRaw)(ASM330LHB_Object_t *, ASM330LHB_AxesRaw_t *);
} ASM330LHB_ACC_Drv_t;

typedef struct
{
  int32_t (*Enable)(ASM330LHB_Object_t *);
  int32_t (*Disable)(ASM330LHB_Object_t *);
  int32_t (*GetSensitivity)(ASM330LHB_Object_t *, float *);
  int32_t (*GetOutputDataRate)(ASM330LHB_Object_t *, float *);
  int32_t (*SetOutputDataRate)(ASM330LHB_Object_t *, float);
  int32_t (*GetFullScale)(ASM330LHB_Object_t *, int32_t *);
  int32_t (*SetFullScale)(ASM330LHB_Object_t *, int32_t);
  int32_t (*GetAxes)(ASM330LHB_Object_t *, ASM330LHB_Axes_t *);
  int32_t (*GetAxesRaw)(ASM330LHB_Object_t *, ASM330LHB_AxesRaw_t *);
} ASM330LHB_GYRO_Drv_t;

typedef union
{
  int16_t i16bit[3];
  uint8_t u8bit[6];
} asm330lhb_axis3bit16_t;

typedef union
{
  int16_t i16bit;
  uint8_t u8bit[2];
} asm330lhb_axis1bit16_t;

typedef union
{
  int32_t i32bit[3];
  uint8_t u8bit[12];
} asm330lhb_axis3bit32_t;

typedef union
{
  int32_t i32bit;
  uint8_t u8bit[4];
} asm330lhb_axis1bit32_t;

/**
  * @}
  */

/** @defgroup ASM330LHB_Exported_Constants ASM330LHB Exported Constants
  * @{
  */

#define ASM330LHB_OK                       0
#define ASM330LHB_ERROR                   -1

#define ASM330LHB_I2C_BUS                 0U
#define ASM330LHB_SPI_4WIRES_BUS          1U
#define ASM330LHB_SPI_3WIRES_BUS          2U
#define ASM330LHB_I3C_BUS                 3U

#define ASM330LHB_ACC_SENSITIVITY_FS_2G   0.061f
#define ASM330LHB_ACC_SENSITIVITY_FS_4G   0.122f
#define ASM330LHB_ACC_SENSITIVITY_FS_8G   0.244f
#define ASM330LHB_ACC_SENSITIVITY_FS_16G  0.488f

#define ASM330LHB_GYRO_SENSITIVITY_FS_125DPS     4.375f
#define ASM330LHB_GYRO_SENSITIVITY_FS_250DPS     8.750f
#define ASM330LHB_GYRO_SENSITIVITY_FS_500DPS    17.500f
#define ASM330LHB_GYRO_SENSITIVITY_FS_1000DPS   35.000f
#define ASM330LHB_GYRO_SENSITIVITY_FS_2000DPS   70.000f
#define ASM330LHB_GYRO_SENSITIVITY_FS_4000DPS  140.000f

/**
  * @}
  */

/** @addtogroup ASM330LHB_Exported_Functions ASM330LHB Exported Functions
  * @{
  */

int32_t ASM330LHB_RegisterBusIO(ASM330LHB_Object_t *pObj, ASM330LHB_IO_t *pIO);
int32_t ASM330LHB_Init(ASM330LHB_Object_t *pObj);
int32_t ASM330LHB_DeInit(ASM330LHB_Object_t *pObj);
int32_t ASM330LHB_ReadID(ASM330LHB_Object_t *pObj, uint8_t *Id);
int32_t ASM330LHB_GetCapabilities(ASM330LHB_Object_t *pObj, ASM330LHB_Capabilities_t *Capabilities);

int32_t ASM330LHB_ACC_Enable(ASM330LHB_Object_t *pObj);
int32_t ASM330LHB_ACC_Disable(ASM330LHB_Object_t *pObj);
int32_t ASM330LHB_ACC_GetSensitivity(ASM330LHB_Object_t *pObj, float *Sensitivity);
int32_t ASM330LHB_ACC_GetOutputDataRate(ASM330LHB_Object_t *pObj, float *Odr);
int32_t ASM330LHB_ACC_SetOutputDataRate(ASM330LHB_Object_t *pObj, float Odr);
int32_t ASM330LHB_ACC_GetFullScale(ASM330LHB_Object_t *pObj, int32_t *FullScale);
int32_t ASM330LHB_ACC_SetFullScale(ASM330LHB_Object_t *pObj, int32_t FullScale);
int32_t ASM330LHB_ACC_GetAxesRaw(ASM330LHB_Object_t *pObj, ASM330LHB_AxesRaw_t *Value);
int32_t ASM330LHB_ACC_GetAxes(ASM330LHB_Object_t *pObj, ASM330LHB_Axes_t *Acceleration);

int32_t ASM330LHB_GYRO_Enable(ASM330LHB_Object_t *pObj);
int32_t ASM330LHB_GYRO_Disable(ASM330LHB_Object_t *pObj);
int32_t ASM330LHB_GYRO_GetSensitivity(ASM330LHB_Object_t *pObj, float *Sensitivity);
int32_t ASM330LHB_GYRO_GetOutputDataRate(ASM330LHB_Object_t *pObj, float *Odr);
int32_t ASM330LHB_GYRO_SetOutputDataRate(ASM330LHB_Object_t *pObj, float Odr);
int32_t ASM330LHB_GYRO_GetFullScale(ASM330LHB_Object_t *pObj, int32_t *FullScale);
int32_t ASM330LHB_GYRO_SetFullScale(ASM330LHB_Object_t *pObj, int32_t FullScale);
int32_t ASM330LHB_GYRO_GetAxesRaw(ASM330LHB_Object_t *pObj, ASM330LHB_AxesRaw_t *Value);
int32_t ASM330LHB_GYRO_GetAxes(ASM330LHB_Object_t *pObj, ASM330LHB_Axes_t *AngularRate);

int32_t ASM330LHB_Read_Reg(ASM330LHB_Object_t *pObj, uint8_t reg, uint8_t *Data);
int32_t ASM330LHB_Write_Reg(ASM330LHB_Object_t *pObj, uint8_t reg, uint8_t Data);

int32_t ASM330LHB_ACC_Get_DRDY_Status(ASM330LHB_Object_t *pObj, uint8_t *Status);
int32_t ASM330LHB_GYRO_Get_DRDY_Status(ASM330LHB_Object_t *pObj, uint8_t *Status);

int32_t ASM330LHB_Set_Mem_Bank(ASM330LHB_Object_t *pObj, uint8_t Val);

/**
  * @}
  */

/** @addtogroup ASM330LHB_Exported_Variables ASM330LHB Exported Variables
  * @{
  */

extern ASM330LHB_CommonDrv_t ASM330LHB_COMMON_Driver;
extern ASM330LHB_ACC_Drv_t ASM330LHB_ACC_Driver;
extern ASM330LHB_GYRO_Drv_t ASM330LHB_GYRO_Driver;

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
