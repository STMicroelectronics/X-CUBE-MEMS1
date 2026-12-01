/**
  ******************************************************************************
  * File Name          : app_mems.c
  * Description        : This file provides code for the configuration
  *                      of the STMicroelectronics.X-CUBE-MEMS1.13.1.0 instances.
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

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "app_mems.h"
#include "main.h"
#include <stdio.h>

#include "stm32u5xx_hal.h"
#include "stm32u5xx_nucleo.h"
#include "com.h"
#include "demo_serial.h"
#include "bsp_ip_conf.h"
#include "fw_version.h"
#include "motion_fmil_manager.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define DWT_LAR_KEY  0xC5ACCE55 /* DWT register unlock key */
#define ALGO_FREQ  200U /* Algorithm frequency 200Hz */
#define ACC_ODR  ((float)ALGO_FREQ)
#define ACC_FS  2U /* FS = <-2g, 2g> */
#define GYRO_ODR  ((float)ALGO_FREQ)
#define GYRO_FS  1000U /* FS = <-1000dps, 1000dps> */
#define FROM_MG_TO_G  0.001f
#define FROM_G_TO_MG  1000.0f
#define FROM_MDPS_TO_DPS  0.001f
#define FROM_DPS_TO_MDPS  1000.0f
#define FROM_S_TO_MS  1000U
#define CLOCK_4KHZ    4000 /* TIM counter clock 4 kHz */
#define CLOCK_2KHZ    2000 /* TIM counter clock 2 kHz */

/* Public variables ----------------------------------------------------------*/
volatile uint32_t SensorsEnabled = 0;
char LibVersion[35];
int32_t LibVersionLen;
volatile uint8_t SensorReadRequest = 0;
uint8_t UseOfflineData = 0;
offline_data_t OfflineData[OFFLINE_DATA_SIZE];
int32_t OfflineDataReadIndex = 0;
int32_t OfflineDataWriteIndex = 0;
int32_t OfflineDataCount = 0;
uint32_t AlgoFreq = ALGO_FREQ;

/* Extern variables ----------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static float AccValue[IMU_MAX][3];   /* Acceleration [g] */
static float GyroValue[IMU_MAX][3];  /* Angular rate [dps] */
static uint8_t MsgIndex = 0;

/* Private function prototypes -----------------------------------------------*/
static void MX_FusionMultiIMULite_2xASM330LHB_Init(void);
static void MX_FusionMultiIMULite_2xASM330LHB_Process(void);
static void FMIL_Data_Handler(Msg_t *Msg);
static void Init_Sensors(void);
static void Time_Handler(Msg_t *Msg);
static void Accelero_Sensor_Handler(Msg_t *Msg, uint8_t Imu);
static void Gyro_Sensor_Handler(Msg_t *Msg, uint8_t Imu);
static void TIM_Config(uint32_t Freq);
static void DWT_Init(void);
static void DWT_Start(void);
static uint64_t DWT_GetTickUS(void);

#ifdef BSP_IP_MEMS_INT1_PIN_NUM
static void MEMS_INT1_Force_Low(void);
static void MEMS_INT1_Init(void);
#endif

#ifdef BSP_IP_MEMS_INT3_PIN_NUM
static void MEMS_INT3_Force_Low(void);
static void MEMS_INT3_Init(void);
#endif

void MX_MEMS_Init(void)
{
  /* USER CODE BEGIN SV */

  /* USER CODE END SV */

  /* USER CODE BEGIN MEMS_Init_PreTreatment */

  /* USER CODE END MEMS_Init_PreTreatment */

  /* Initialize the peripherals and the MEMS components */

  MX_FusionMultiIMULite_2xASM330LHB_Init();

  /* USER CODE BEGIN MEMS_Init_PostTreatment */

  /* USER CODE END MEMS_Init_PostTreatment */
}

/*
 * LM background task
 */
void MX_MEMS_Process(void)
{
  /* USER CODE BEGIN MEMS_Process_PreTreatment */

  /* USER CODE END MEMS_Process_PreTreatment */

  MX_FusionMultiIMULite_2xASM330LHB_Process();

  /* USER CODE BEGIN MEMS_Process_PostTreatment */

  /* USER CODE END MEMS_Process_PostTreatment */
}

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Period elapsed callback
  * @param  htim pointer to a TIM_HandleTypeDef structure that contains
  *              the configuration information for TIM module.
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == BSP_IP_TIM_HANDLE.Instance)
  {
    SensorReadRequest = 1;
  }
}

/**
  * @brief  Rx Transfer completed callback.
  * @param  huart UART handle.
  * @retval None
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == hcom_uart[COM1].Instance)
  {
    /* Re-Start receiving messages via DMA */
    UART_StartReceiveMsg();
  }
}

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Initialize the application
  * @retval None
  */
static void MX_FusionMultiIMULite_2xASM330LHB_Init(void)
{
#ifdef BSP_IP_MEMS_INT1_PIN_NUM
  /* Force MEMS INT1 pin of the sensor low during startup in order to disable I3C and enable I2C. This function needs
   * to be called only if user wants to disable I3C / enable I2C and didn't put the pull-down resistor to MEMS INT1 pin
   * on his HW setup. This is also the case of usage X-NUCLEO-IKS4A1 or X-NUCLEO-IKS5A1 expansion board together with
   * sensor in DIL24 adapter board where the LDO with internal pull-up is used.
   */
  MEMS_INT1_Force_Low();
#endif

#ifdef BSP_IP_MEMS_INT3_PIN_NUM
  /* Similar setup for second sensor on STEVAL-MKI236A as above.
   * NOTE: INT3 is INT1 of second sensor on STEVAL-MKI236A. On IKS5A1 board it
   *       is 'M_INT_pin16' and must be connected to 'USER_INT' using jumper on
   *       'JP2' */
  MEMS_INT3_Force_Low();
#endif

  /* Initialize LED */
  BSP_LED_Init(LED2);

  /* Initialize Virtual COM Port */
  BSP_COM_Init(COM1);

  /* Initialize Timer */
  BSP_IP_TIM_INIT();

  /* Configure Timer to run with desired algorithm frequency */
  TIM_Config(ALGO_FREQ);

  /* Initialize (disabled) sensors */
  Init_Sensors();

#ifdef BSP_IP_MEMS_INT1_PIN_NUM
  /* Initialize MEMS INT1 pin back to it's default state after I3C disable / I2C enable */
  MEMS_INT1_Init();
#endif

#ifdef BSP_IP_MEMS_INT3_PIN_NUM
  /* Initialize MEMS INT3 pin back to it's default state after I3C disable / I2C enable */
  MEMS_INT3_Init();
#endif

  /* Fusion of Multiple IMUs - Lite API initialization */
  MotionFMIL_manager_init(IMU_MAX);

  /* OPTIONAL */
  /* Get library version */
  MotionFMIL_manager_get_version(LibVersion, &LibVersionLen);

  DWT_Init();
  DWT_Start();

  BSP_LED_On(LED2);
  HAL_Delay(500);
  BSP_LED_Off(LED2);

  /* Start receiving messages via DMA */
  UART_StartReceiveMsg();
}

/**
  * @brief  Process of the application
  * @retval None
  */
static void MX_FusionMultiIMULite_2xASM330LHB_Process(void)
{
  static Msg_t msg_dat;
  static Msg_t msg_cmd;

  if (UART_ReceivedMSG((Msg_t *)&msg_cmd) == 1)
  {
    if (msg_cmd.Data[0] == DEV_ADDR)
    {
      (void)HandleMSG((Msg_t *)&msg_cmd);
    }
  }

  if (SensorReadRequest == 1U)
  {
    SensorReadRequest = 0;

    /* Acquire data from enabled sensors and fill Msg stream */
    Time_Handler(&msg_dat);

    for (int imu = 0; imu < IMU_MAX; imu++)
    {
      Accelero_Sensor_Handler(&msg_dat, imu);
      Gyro_Sensor_Handler(&msg_dat, imu);
    }

    /* Fusion of Multiple IMUs - Lite specific part */
    FMIL_Data_Handler(&msg_dat);

    /* Send data stream */
    INIT_STREAMING_HEADER(&msg_dat);
    msg_dat.Len = MsgIndex;

    if (UseOfflineData == 1U)
    {
      OfflineDataCount--;
      if (OfflineDataCount < 0)
      {
        OfflineDataCount = 0;
      }

      OfflineDataReadIndex++;
      if (OfflineDataReadIndex >= OFFLINE_DATA_SIZE)
      {
        OfflineDataReadIndex = 0;
      }

      if (OfflineDataCount > 0)
      {
        SensorReadRequest = 1;
      }
    }

    UART_SendMsg(&msg_dat);
  }
}

/**
  * @brief  Initialize all sensors
  * @param  None
  * @retval None
  */
static void Init_Sensors(void)
{
  for (int imu = 0; imu < IMU_MAX; imu++)
  {
    BSP_SENSOR_ACC_Init_Instance(imu);
    BSP_SENSOR_GYR_Init_Instance(imu);

    BSP_SENSOR_ACC_SetOutputDataRate_Instance(imu, ACC_ODR);
    BSP_SENSOR_ACC_SetFullScale_Instance(imu, ACC_FS);

    BSP_SENSOR_GYR_SetOutputDataRate_Instance(imu, GYRO_ODR);
    BSP_SENSOR_GYR_SetFullScale_Instance(imu, GYRO_FS);
  }

}

/**
  * @brief  Handles the precise time
  * @param  Msg the time part of the stream
  * @retval None
  */
static void Time_Handler(Msg_t *Msg)
{
  uint64_t time_us;

  time_us = DWT_GetTickUS();
  Serialize_s32(&Msg->Data[3], (int32_t)time_us, 4);

  MsgIndex = 7;
}

/**
  * @brief  Fusion of Multiple IMUs - Lite data handler
  * @param  Msg the Fusion of Multiple IMUs - Lite data part of the stream
  * @retval None
  */
static void FMIL_Data_Handler(Msg_t *Msg)
{
  uint64_t start_time_us = 0U;
  uint64_t elapsed_time_us = 0U;
  MFMIL_input_t data_in;
  MFMIL_output_t data_out;

  if ((SensorsEnabled & ACCELEROMETER_SENSOR) != ACCELEROMETER_SENSOR)
  {
    return;
  }

  if ((SensorsEnabled & GYROSCOPE_SENSOR) != GYROSCOPE_SENSOR)
  {
    return;
  }

  for (int i = 0; i < IMU_MAX; i++)
  {
    data_in.acc[i][0] = AccValue[i][0];
    data_in.acc[i][1] = AccValue[i][1];
    data_in.acc[i][2] = AccValue[i][2];

    data_in.gyro[i][0] = GyroValue[i][0];
    data_in.gyro[i][1] = GyroValue[i][1];
    data_in.gyro[i][2] = GyroValue[i][2];
  }

  /* Run Fusion of Multiple IMUs - Lite algorithm */
  BSP_LED_On(LED2);
  start_time_us = DWT_GetTickUS();
  MotionFMIL_manager_run(&data_in);
  elapsed_time_us = DWT_GetTickUS() - start_time_us;
  BSP_LED_Off(LED2);

  /* Get algorithm output data */
  MotionFMIL_manager_get_data(&data_out);

  /* Fused data */
  FloatToArray(&Msg->Data[MsgIndex]     , data_out.acc[0]);
  FloatToArray(&Msg->Data[MsgIndex +  4], data_out.acc[1]);
  FloatToArray(&Msg->Data[MsgIndex +  8], data_out.acc[2]);
  FloatToArray(&Msg->Data[MsgIndex + 12], data_out.gyro[0]);
  FloatToArray(&Msg->Data[MsgIndex + 16], data_out.gyro[1]);
  FloatToArray(&Msg->Data[MsgIndex + 20], data_out.gyro[2]);

  Serialize_s32(&Msg->Data[MsgIndex + 24], (int32_t)elapsed_time_us, 4);
  MsgIndex += 28;
}

/**
  * @brief  Handles the ACC axes data getting/sending
  * @param  Msg the ACC part of the stream
  * @param  Imu the IMU index
  * @retval None
  */
static void Accelero_Sensor_Handler(Msg_t *Msg, uint8_t Imu)
{
  if ((SensorsEnabled & ACCELEROMETER_SENSOR) == ACCELEROMETER_SENSOR)
  {
    if (UseOfflineData == 1)
    {
      /* Offline data currently not supported in MEMS-Studio for multiple IMU instances */
      AccValue[Imu][0] = 0;
      AccValue[Imu][1] = 0;
      AccValue[Imu][2] = 0;
    }
    else
    {
      char orientation[] = "   ";
      BSP_SENSOR_ACC_GetOrientation(Imu, orientation);

      MOTION_SENSOR_Axes_t acc;
      BSP_SENSOR_ACC_GetAxes_Instance(Imu, &acc);

      AccValue[Imu][0] = acc.x * FROM_MG_TO_G;
      AccValue[Imu][1] = acc.y * FROM_MG_TO_G;
      AccValue[Imu][2] = acc.z * FROM_MG_TO_G;

      MotionFMIL_manager_transform_data(orientation, AccValue[Imu]);
    }

    FloatToArray(&Msg->Data[MsgIndex]    , AccValue[Imu][0]);
    FloatToArray(&Msg->Data[MsgIndex + 4], AccValue[Imu][1]);
    FloatToArray(&Msg->Data[MsgIndex + 8], AccValue[Imu][2]);
    MsgIndex += 12;
  }
}

/**
  * @brief  Handles the GYRO axes data getting/sending
  * @param  Msg the GYRO part of the stream
  * @param  Imu the IMU index
  * @retval None
  */
static void Gyro_Sensor_Handler(Msg_t *Msg, uint8_t Imu)
{
  if ((SensorsEnabled & GYROSCOPE_SENSOR) == GYROSCOPE_SENSOR)
  {
    if (UseOfflineData == 1)
    {
      /* Offline data currently not supported in MEMS-Studio for multiple IMU instances */
      GyroValue[Imu][0] = 0;
      GyroValue[Imu][1] = 0;
      GyroValue[Imu][2] = 0;
    }
    else
    {
      char orientation[] = "   ";
      BSP_SENSOR_GYR_GetOrientation(Imu, orientation);

      MOTION_SENSOR_Axes_t gyro;
      BSP_SENSOR_GYR_GetAxes_Instance(Imu, &gyro);

      GyroValue[Imu][0] = gyro.x * FROM_MDPS_TO_DPS;
      GyroValue[Imu][1] = gyro.y * FROM_MDPS_TO_DPS;
      GyroValue[Imu][2] = gyro.z * FROM_MDPS_TO_DPS;

      MotionFMIL_manager_transform_data(orientation, GyroValue[Imu]);
    }

    FloatToArray(&Msg->Data[MsgIndex]    , GyroValue[Imu][0]);
    FloatToArray(&Msg->Data[MsgIndex + 4], GyroValue[Imu][1]);
    FloatToArray(&Msg->Data[MsgIndex + 8], GyroValue[Imu][2]);
    MsgIndex += 12;
  }
}

/**
  * @brief  Timer configuration
  * @param  Freq the desired Timer frequency
  * @retval None
  */
static void TIM_Config(uint32_t Freq)
{
  uint32_t tim_counter_clock;

  if (SystemCoreClock > 120000000)
  {
    tim_counter_clock = CLOCK_4KHZ; /* TIM counter clock 4 kHz */
  }
  else
  {
    tim_counter_clock = CLOCK_2KHZ; /* TIM counter clock 2 kHz */
  }
  uint32_t prescaler_value = (uint32_t)((SystemCoreClock / tim_counter_clock) - 1);
  uint32_t period = (tim_counter_clock / Freq) - 1;

  BSP_IP_TIM_HANDLE.Init.Prescaler = prescaler_value;
  BSP_IP_TIM_HANDLE.Init.CounterMode = TIM_COUNTERMODE_UP;
  BSP_IP_TIM_HANDLE.Init.Period = period;
  BSP_IP_TIM_HANDLE.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  BSP_IP_TIM_HANDLE.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&BSP_IP_TIM_HANDLE) != HAL_OK)
  {
    Error_Handler();
  }
}

#ifdef BSP_IP_MEMS_INT1_PIN_NUM
/**
  * @brief  Force MEMS INT1 pin low
  * @param  None
  * @retval None
  */
static void MEMS_INT1_Force_Low(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = BSP_IP_MEMS_INT1_PIN_NUM;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BSP_IP_MEMS_INT1_GPIOX, &GPIO_InitStruct);

  HAL_GPIO_WritePin(BSP_IP_MEMS_INT1_GPIOX, BSP_IP_MEMS_INT1_PIN_NUM, GPIO_PIN_RESET);
}

/**
  * @brief  Configure MEMS INT1 pin to the default state
  * @param  None
  * @retval None
  */
static void MEMS_INT1_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = BSP_IP_MEMS_INT1_PIN_NUM;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BSP_IP_MEMS_INT1_GPIOX, &GPIO_InitStruct);
}
#endif

#ifdef BSP_IP_MEMS_INT3_PIN_NUM
/**
  * @brief  Force MEMS INT3 pin low
  * @param  None
  * @retval None
  */
static void MEMS_INT3_Force_Low(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = BSP_IP_MEMS_INT3_PIN_NUM;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BSP_IP_MEMS_INT3_GPIOX, &GPIO_InitStruct);

  HAL_GPIO_WritePin(BSP_IP_MEMS_INT3_GPIOX, BSP_IP_MEMS_INT3_PIN_NUM, GPIO_PIN_RESET);
}

/**
  * @brief  Configure MEMS INT3 pin to the default state
  * @param  None
  * @retval None
  */
static void MEMS_INT3_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = BSP_IP_MEMS_INT3_PIN_NUM;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BSP_IP_MEMS_INT3_GPIOX, &GPIO_InitStruct);
}
#endif

/**
  * @brief  Initialize DWT register for counting clock cycles purpose
  * @param  None
  * @retval None
  */
static void DWT_Init(void)
{
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; /* Disable counter */
}

/**
  * @brief  Start counting clock cycles
  * @param  None
  * @retval None
  */
static void DWT_Start(void)
{
  DWT->CYCCNT = 0; /* Clear count of clock cycles */
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk; /* Enable counter */
}

/**
  * @brief  Get relative time in micro seconds
  * @note   Call at least every 2^32 cycles
  * @retval Relative time in micro seconds
  */
static uint64_t DWT_GetTickUS(void)
{
  static uint64_t last_cycle_count_64 = 0;
  uint32_t clock_MHz = HAL_RCC_GetHCLKFreq() / 1000000;

  __disable_irq();
  last_cycle_count_64 += DWT->CYCCNT - (uint32_t)(last_cycle_count_64);
  uint64_t result = last_cycle_count_64;
  __enable_irq();

  return result / clock_MHz;
}

#ifdef __cplusplus
}
#endif
