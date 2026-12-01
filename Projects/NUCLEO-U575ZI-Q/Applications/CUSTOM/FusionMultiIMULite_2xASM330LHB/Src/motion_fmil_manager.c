/**
  ******************************************************************************
  * @file    motion_fmil_manager.c
  * @author  MEMS Software Solutions Team
  * @brief   This file contains Fusion of Multiple IMUs - Lite interface
  *          functions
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
#include "motion_fmil_manager.h"

/** @addtogroup MOTION_APPLICATIONS MOTION APPLICATIONS
  * @{
  */

/** @addtogroup FUSION_MULTIPLE_IMU_LITE FUSION MULTIPLE IMU LITE
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void calc_matrix(char orientation[], float matrix[][3]);

/* Public functions ----------------------------------------------------------*/

/**
  * @brief  Initialize the MotionFMIL engine
  * @param  count  Number of IMUs used (can be 2 or 4)
  * @retval None
  */
void MotionFMIL_manager_init(int count)
{
  MotionFMIL_initialize(count);
}

/**
  * @brief  Run Fusion of Multiple IMUs - Lite algorithm
  * @param  data  pointer to input data structure
  * @retval None
  */
void MotionFMIL_manager_run(MFMIL_input_t *data)
{
  MotionFMIL_run(data);
}

/**
  * @brief  Get the algorithm parameters
  * @param  data  pointer to output data structure
  * @retval None
  */
void MotionFMIL_manager_get_data(MFMIL_output_t *data)
{
  MotionFMIL_getFused_IMU_Data(data);
}

/**
  * @brief  Get the library version
  * @param  version  Library version string (must be array of 35 char)
  * @param  length   Library version string length
  * @retval None
  */
void MotionFMIL_manager_get_version(char *version, int32_t *length)
{
  *length = (int)MotionFMIL_GetLibVersion(version);
}

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Transform sensor data from sensor frame to device frame
  * @param  orientation  Sensor orientation
  * @param  data         Sensor data
  * @retval None
  */
void MotionFMIL_manager_transform_data(char orientation[], float data[])
{
  float matrix[3][3];
  calc_matrix(orientation, matrix);

  float axes[3];

  axes[0] = matrix[0][0] * data[0]  +  matrix[0][1] * data[1]  +  matrix[0][2] * data[2];
  axes[1] = matrix[1][0] * data[0]  +  matrix[1][1] * data[1]  +  matrix[1][2] * data[2];
  axes[2] = matrix[2][0] * data[0]  +  matrix[2][1] * data[1]  +  matrix[2][2] * data[2];

  data[0] = axes[0];
  data[1] = axes[1];
  data[2] = axes[2];
}

/**
  * @brief  Calculate orientation transformation matrix
  *         Target orientation given by library is: East-North-Up
  * @param  orientation  Sensor orientation
  * @param  matrix       Sensor frame to device frame transformation matrix
  * @retval None
  */
static void calc_matrix(char orientation[], float matrix[][3])
{
  matrix[0][0] = (orientation[0] == 'e') ?  1
               : (orientation[0] == 'w') ? -1
               :                            0;

  matrix[0][1] = (orientation[1] == 'e') ?  1
               : (orientation[1] == 'w') ? -1
               :                            0;

  matrix[0][2] = (orientation[2] == 'e') ?  1
               : (orientation[2] == 'w') ? -1
               :                            0;

  matrix[1][0] = (orientation[0] == 'n') ?  1
               : (orientation[0] == 's') ? -1
               :                            0;

  matrix[1][1] = (orientation[1] == 'n') ?  1
               : (orientation[1] == 's') ? -1
               :                            0;

  matrix[1][2] = (orientation[2] == 'n') ?  1
               : (orientation[2] == 's') ? -1
               :                            0;

  matrix[2][0] = (orientation[0] == 'u') ?  1
               : (orientation[0] == 'd') ? -1
               :                            0;

  matrix[2][1] = (orientation[1] == 'u') ?  1
               : (orientation[1] == 'd') ? -1
               :                            0;

  matrix[2][2] = (orientation[2] == 'u') ?  1
               : (orientation[2] == 'd') ? -1
               :                            0;
}

/**
  * @}
  */

/**
  * @}
  */
