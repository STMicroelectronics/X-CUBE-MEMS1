/**
  ******************************************************************************
  * @file    motion_ph_manager.c
  * @author  MEMS Software Solutions Team
  * @brief   This file contains Pedometer for Hearables interface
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
#include "motion_ph_manager.h"

/** @addtogroup MOTION_APPLICATIONS MOTION APPLICATIONS
  * @{
  */

/** @addtogroup PEDOMETER_FOR_HEARABLES PEDOMETER FOR HEARABLES
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void calc_matrix(char orientation[], float matrix[][3]);

/* Public functions ----------------------------------------------------------*/

/**
  * @brief  Initialize the MotionPH engine
  * @param  None
  * @retval None
  */
void MotionPH_manager_init(void)
{
  MotionPH_Initialize();
}

/**
  * @brief  Reset the MotionPH engine
  * @param  None
  * @retval None
  */
void MotionPH_manager_reset(void)
{
  MotionPH_Reset();
}

/**
  * @brief  Process the input data and update the pedometer state
  * @param  data  pointer to input data structure
  * @retval None
  */
void MotionPH_manager_process(const MPH_input_t *data)
{
  MotionPH_Process(data);
}

/**
  * @brief  Retrieve the current recognized activity
  * @param  data  pointer to output data structure
  * @retval None
  */
void MotionPH_manager_get_output_data(MPH_output_t *data)
{
  MotionPH_GetOutputData(data);
}

/**
  * @brief  Get the library version
  * @param  version  Library version string (must be array of 35 char)
  * @param  length   Library version string length
  * @retval None
  */
void MotionPH_manager_get_version(char *version, int32_t *length)
{
  *length = (int)MotionPH_GetLibVersion(version);
}

/**
  * @brief  Transform sensor data from sensor frame to device frame
  * @param  orientation  Sensor orientation
  * @param  data         Sensor data
  * @retval None
  */
void MotionPH_manager_transform_data(char orientation[], float data[])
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

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Calculate orientation transformation matrix
  *         Target orientation given by library is: North-Down-West
  * @param  orientation  Sensor orientation
  * @param  matrix       Sensor frame to device frame transformation matrix
  * @retval None
  */
static void calc_matrix(char orientation[], float matrix[][3])
{
  matrix[0][0] = (orientation[0] == 'n') ?  1
               : (orientation[0] == 's') ? -1
               :                            0;

  matrix[0][1] = (orientation[1] == 'n') ?  1
               : (orientation[1] == 's') ? -1
               :                            0;

  matrix[0][2] = (orientation[2] == 'n') ?  1
               : (orientation[2] == 's') ? -1
               :                            0;

  matrix[1][0] = (orientation[0] == 'd') ?  1
               : (orientation[0] == 'u') ? -1
               :                            0;

  matrix[1][1] = (orientation[1] == 'd') ?  1
               : (orientation[1] == 'u') ? -1
               :                            0;

  matrix[1][2] = (orientation[2] == 'd') ?  1
               : (orientation[2] == 'u') ? -1
               :                            0;

  matrix[2][0] = (orientation[0] == 'w') ?  1
               : (orientation[0] == 'e') ? -1
               :                            0;

  matrix[2][1] = (orientation[1] == 'w') ?  1
               : (orientation[1] == 'e') ? -1
               :                            0;

  matrix[2][2] = (orientation[2] == 'w') ?  1
               : (orientation[2] == 'e') ? -1
               :                            0;
}

/**
  * @}
  */

/**
  * @}
  */
