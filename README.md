
# TMAG5273 STM32 Driver

STM32 HAL-based driver for the Texas Instruments TMAG5273 3D Hall-effect magnetic sensor.

## Features

- I2C communication using STM32 HAL.
- Support for TMAG5273 configuration registers.
- Multiple sensor instances.
- Configurable I2C address.
- Magnetic field and temperature acquisition.
- Raw data and physical unit conversion.

## Hardware

- Sensor: Texas Instruments TMAG5273.
- MCU: STM32.
- Interface: I2C.

## Installation

Copy the following files into your STM32 project:

- `Inc/tmag5273.h`
- `Src/tmag5273.c`

Include `tmag5273.h` in your application and configure the I2C interface.

## Dependencies

- STM32 HAL.
- STM32 I2C peripheral.

## Documentation

See the project documentation and the Texas Instruments TMAG5273 datasheet.

## License

This project is distributed under the MIT License.
