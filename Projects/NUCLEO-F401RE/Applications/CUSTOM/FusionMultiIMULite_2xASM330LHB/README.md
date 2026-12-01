
## <b>FusionMultiIMULite_2xASM330LHB Application Description</b>

This application shows how to use [MotionFMIL - Fusion of Multiple IMUs -
Lite](https://www.st.com/resource/en/user_manual/umxxxx-getting-started-with-motionfmil-fusion-of-multiple-imus-lite-in-xcubemems1-expansion-for-stm32cube-stmicroelectronics.pdf)
library to fuse multiple accelerometer and multiple gyroscope sensors data (2
x ASM330LHB DIL24 board) to calculate accelerometer and gyroscope sensors data
with higher accuracy.

Data are sent from a Nucleo board using UART to a connected PC or Desktop.

To run the application, it is needed to install and launch the [MEMS
Studio](https://www.st.com/en/development-tools/mems-studio.html) on the PC.

After connection has been established:

  - the user can view accelerometer and gyroscope data of both instances of
    ASM330LHB
  - the user can perform the fusion of accelerometer and gyroscope data of
    both instances of ASM330LHB
  - the user can view fused accelerometer and gyroscope data

### <b>Keywords</b>

MEMS, I2C, VCOM


### <b>Directory contents</b>

  - Binary - contains binary file to be directly downloaded to corresponding HW
  - EWARM - contains project files for IAR toolchain
  - Inc - contains header files
  - MDK-ARM - contains project files for Keil µVision toolchain
  - Src - contains source files
  - STM32CubeIDE - contains project files for STM32CubeIDE toolchain


### <b>Hardware and Software environment</b>

  - This example runs on STM32 Nucleo devices with with STEVAL-MKI236A (2 x
    ASM330LHB DIL24) attached
  - This example has been tested with STMicroelectronics:
    - NUCLEO-F401RE RevC board
    - NUCLEO-G0B1RE RevC board
    - NUCLEO-U385RG-Q RevC board
    - NUCLEO-U575ZI-Q RevC board


ADDITIONAL_BOARD : STEVAL-MKI236A https://www.st.com/en/evaluation-tools/steval-mki236a.html
ADDITIONAL_COMP : ASM330LHB https://www.st.com/en/mems-and-sensors/asm330lhb.html


### <b>How to use it?</b>

In order to make the program work, you must do the following:

  - WARNING: before opening the project with any toolchain be sure your folder
    installation path is not too in-depth since the toolchain may report
    errors after building
  - Open your preferred toolchain
  - Rebuild all files and load your image into target memory
  - Run the FW application
  - Alternatively, you can download the pre-built binary in "Binary" folder
    included in the distributed package


### <b>Author</b>

STMicroelectronics


### <b>License</b>

Copyright (c) 2026 STMicroelectronics.
All rights reserved.

This software is licensed under terms that can be found in the LICENSE file in the root directory of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
