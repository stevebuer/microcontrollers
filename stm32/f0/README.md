# STM32F0 MCU Series

ARM Cortex M0 @ 48 Mhz

<img src="../stm32f030f4p6.jpg" width="300">

* [STM32F030F4P6](STM32F030F4P6.md)
* STM32F0DISCOVERY

## Firmware Package

[STM32F0 (CMSIS) Github](https://github.com/STMicroelectronics/STM32CubeF0)

## Toolchain

* STM32CubeMX
* GCC

## Programming

Programming is performed via STLink adapter, supported by *stlink-tools* package on Debian.

* st-flash
* st-info
* st-trace
* st-util

### Misc

Shell Variables

```
export CC=arm-none-eabi-gcc
export AS=arm-none-eabi-as
export OBJCOPY=arm-none-eabi-objcopy
export CFLAGS="-ICore/Inc -IUser"
alias mcc="$CC $CFLAGS"
```
## References

1. [STM32F030F4 Datasheet](https://www.st.com/resource/en/datasheet/stm32f030f4.pdf)
2. [RM0360 Programmer's Reference Manual](https://www.st.com/resource/en/reference_manual/dm00091010-stm32f030x4x6x8xc-and-stm32f070x6xb-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)
