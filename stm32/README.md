# ST Micro STM32

<img src="STM32FxCxT6-devboard.jpg" width="200">

I have several boards from this family

* STM32F030F4P6 minimal board
* STM32VLDISCOVERY
* STM32F103C8T6 "Blue Pill"

# Development Notes

STM32Cube is the ST configuration and development system that includes

* STM32CubeMX graphical configuration and code generation tool
* Cortex Microcontroller Software Interface Standard (CMSIS) for each family e.g. STM32CubeF1 which provides
    - Board Support Package (for devices on ST Dev Boards: displays, etc)
    - STM32 HAL
    - Lower Layer (LL) APIs which provide expert access for certain peripherals
    - Middleware components: RTOS, USB, Filesytem, Graphics
    - Example programs

# Development Tools

* STM32Cube IDE
* Keil MDK-ARM
* IAR Embedded Workbench
* PlatformIO (vsCode)
* GCC-ARM, Makefile, OpenOCD, STM32CubeMX

# Programming

Programming of the chips is accomplished via an ST-Link adapter and software.

On Linux the *stlink-tools* package is available.

# References

* [STM32 Arm Cortex MCUs](https://www.st.com/en/microcontrollers-microprocessors/stm32-32-bit-arm-cortex-mcus.html)
