/*
 * tmag5273.h
 *
 * TMAG5273 Driver
 *
 * Created on: 1 Dec 2026
 * Author: amart
 */

#ifndef TMAG5273_H
#define TMAG5273_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32l4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/*----------------------------------------------------------
 * VERSION
 *----------------------------------------------------------*/

#define TMAG5273_DRIVER_VERSION_MAJOR    1U
#define TMAG5273_DRIVER_VERSION_MINOR    0U
#define TMAG5273_DRIVER_VERSION_PATCH    0U

/*----------------------------------------------------------
 * MANUFACTURER INFORMATION AND DEVICE MODEL
 *----------------------------------------------------------*/
#define TMAG5273_EXPECTED_DEVICE_ID          0x01U
#define TMAG5273_EXPECTED_MANUFACTURER_LSB   0x49U
#define TMAG5273_EXPECTED_MANUFACTURER_MSB   0x54U

/*----------------------------------------------------------
 * CONSTANTS
 *----------------------------------------------------------*/

/* I2C address: 7-bit format */

#define TMAG5273_DEFAULT_ADDRESS         0x35U

/*----------------------------------------------------------
 * REGISTER MAP
 *----------------------------------------------------------*/
/* Configuration Registers */
#define TMAG5273_REG_DEVICE_CONFIG_1       0x00U
#define TMAG5273_REG_DEVICE_CONFIG_2       0x01U
#define TMAG5273_REG_SENSOR_CONFIG_1       0x02U
#define TMAG5273_REG_SENSOR_CONFIG_2       0x03U
#define TMAG5273_REG_X_THR_CONFIG          0x04U
#define TMAG5273_REG_Y_THR_CONFIG          0x05U
#define TMAG5273_REG_Z_THR_CONFIG          0x06U
#define TMAG5273_REG_T_CONFIG              0x07U
#define TMAG5273_REG_INT_CONFIG_1          0x08U
#define TMAG5273_REG_MAG_GAIN_CONFIG       0x09U
#define TMAG5273_REG_MAG_OFFSET_CONFIG_1   0x0AU
#define TMAG5273_REG_MAG_OFFSET_CONFIG_2   0x0BU
#define TMAG5273_REG_I2C_ADDRESS           0x0CU

/* Identification Registers */
#define TMAG5273_REG_DEVICE_ID             0x0DU
#define TMAG5273_REG_MANUFACTURER_ID_LSB   0x0EU
#define TMAG5273_REG_MANUFACTURER_ID_MSB   0x0FU

/* Measurement Result Registers */
#define TMAG5273_REG_T_MSB_RESULT          0x10U
#define TMAG5273_REG_T_LSB_RESULT          0x11U
#define TMAG5273_REG_X_MSB_RESULT          0x12U
#define TMAG5273_REG_X_LSB_RESULT          0x13U
#define TMAG5273_REG_Y_MSB_RESULT          0x14U
#define TMAG5273_REG_Y_LSB_RESULT          0x15U
#define TMAG5273_REG_Z_MSB_RESULT          0x16U
#define TMAG5273_REG_Z_LSB_RESULT          0x17U

/* Conversion Status Register */
#define TMAG5273_REG_CONV_STATUS           0x18U

/* Angle and Magnitude Result Registers */
#define TMAG5273_REG_ANGLE_RESULT_MSB      0x19U
#define TMAG5273_REG_ANGLE_RESULT_LSB      0x1AU
#define TMAG5273_REG_MAGNITUDE_RESULT      0x1BU

/* Device Status Register */
#define TMAG5273_REG_DEVICE_STATUS         0x1CU

/* Conversion status bits */
#define TMAG5273_STATUS_RESULT_READY       0x01U
#define TMAG5273_STATUS_DIAG_FAIL          0x02U
#define TMAG5273_STATUS_POR                0x10U


/*----------------------------------------------------------
 * CONSTANTS
 *----------------------------------------------------------*/
/* Temperature sensor */
#define TMAG5273_T_ADC_T0				   17508U
#define TMAG5273_T_SENS_T0				   25U
#define TMAG5273_T_ADC_RES				   58U


/*----------------------------------------------------------
 * ERROR CODES
 *----------------------------------------------------------*/

typedef enum
{
    TMAG5273_OK = 0,
    TMAG5273_ERROR,
    TMAG5273_ERROR_PARAM,
    TMAG5273_ERROR_I2C,
    TMAG5273_ERROR_ID,
	TMAG5273_ERROR_ID_MODEL,
    TMAG5273_ERROR_TIMEOUT,
    TMAG5273_ERROR_CRC,
    TMAG5273_ERROR_NOT_INITIALIZED,
	TMAG5273_ERROR_BUSY

} TMAG5273_Status_t;


/*-----------------------------------------------------------------------------
 * SENSOR CONFIGURATION TYPES
 *---------------------------------------------------------------------------*/

/*------------------- DEVICE_CONFIG_1 ---------------------------------------*/

/* Enables I2C CRC byte to be sent.*/
typedef enum
{
	TMAG5273_CRC_DISABLED = 0,
	TMAG5273_CRC_ENABLED  = 1
} TMAG5273_CRC_Enable_t;

/*Temperature coefficient of the magnet*/
typedef enum
{
	TMAG5273_TEMPCO_NO_COMPENSATION = 0,
	TMAG5273_TEMPCO_NDBFE = 		  1,
	TMAG5273_TEMPCO_CERAMIC = 		  3
} TMAG5273_TempCompensation_t;

/*Enables additional sampling of the sensor data to reduce the noise
effect (or to increase resolution)*/
typedef enum
{
	TMAG5273_CONV_AVG_1X  = 0,
	TMAG5273_CONV_AVG_2X  = 1,
	TMAG5273_CONV_AVG_4X  = 2,
	TMAG5273_CONV_AVG_8X  = 3,
	TMAG5273_CONV_AVG_16X = 4,
	TMAG5273_CONV_AVG_32X = 5
} TMAG5273_Averaging_t;

/*Defines the I2C read mode*/
typedef enum
{
	TMAG5273_I2C_RD_STANDARD = 0,
	TMAG5273_I2C_RD_16BIT    = 1,
	TMAG5273_I2C_RD_8BIT     = 2
} TMAG5273_I2CReadMode_t;


/*------------------- DEVICE_CONFIG_2 ---------------------------------------*/
/* Select thresholds for the interrupt function */
typedef enum
{
    TMAG5273_THR_HYST_COMPLEMENT = 0,
    TMAG5273_THR_HYST_7LSB       = 1
} TMAG5273_THR_HYST_t;

/* I2C glitch filter */
typedef enum
{
    TMAG5273_I2C_GLITCH_FILTER_ON  = 0,
    TMAG5273_I2C_GLITCH_FILTER_OFF = 1
} TMAG5273_I2C_GLITCH_FILTER_t;

/* Selects between low active current and low-noise modes */
typedef enum
{
    TMAG5273_LP_LOW_CURRENT = 0,
    TMAG5273_LP_LOW_NOISE   = 1
} TMAG5273_LP_LN_t;

/* Selects a condition which initiates a single conversion based
off already configured registers */
typedef enum
{
    TMAG5273_TRIGGER_I2C = 0,
    TMAG5273_TRIGGER_INT = 1
} TMAG5273_TriggerMode_t;

/* Selects the device operating mode */
typedef enum
{
	TMAG5273_MODE_STANDBY       = 0,
	TMAG5273_MODE_SLEEP         = 1,
	TMAG5273_MODE_CONTINUOUS    = 2,
	TMAG5273_MODE_WAKE_UP_SLEEP = 3
} TMAG5273_OperatingMode_t;


/*------------------- SENSOR_CONFIG_1 ---------------------------------------*/
/* Enables data acquisition of the magnetic axis channel(s) */
typedef enum
{
    TMAG5273_MAG_CH_OFF = 0x0,

    TMAG5273_MAG_CH_X   = 0x1,
    TMAG5273_MAG_CH_Y   = 0x2,
    TMAG5273_MAG_CH_XY  = 0x3,
    TMAG5273_MAG_CH_Z   = 0x4,
    TMAG5273_MAG_CH_ZX  = 0x5,
    TMAG5273_MAG_CH_YZ  = 0x6,
    TMAG5273_MAG_CH_XYZ = 0x7,
    TMAG5273_MAG_CH_XYX = 0x8,
    TMAG5273_MAG_CH_YXY = 0x9,
    TMAG5273_MAG_CH_YZY = 0xA,
    TMAG5273_MAG_CH_XZX = 0xB

} TMAG5273_MagneticChannels_t;

/* Selects the time spent in low power mode between conversions
when OPERATING_MODE =11b */
typedef enum
{
    TMAG5273_SLEEPTIME_1MS     = 0x0,
    TMAG5273_SLEEPTIME_5MS     = 0x1,
    TMAG5273_SLEEPTIME_10MS    = 0x2,
    TMAG5273_SLEEPTIME_15MS    = 0x3,
    TMAG5273_SLEEPTIME_20MS    = 0x4,
    TMAG5273_SLEEPTIME_30MS    = 0x5,
    TMAG5273_SLEEPTIME_50MS    = 0x6,
    TMAG5273_SLEEPTIME_100MS   = 0x7,
    TMAG5273_SLEEPTIME_500MS   = 0x8,
    TMAG5273_SLEEPTIME_1000MS  = 0x9,
    TMAG5273_SLEEPTIME_2000MS  = 0xA,
    TMAG5273_SLEEPTIME_5000MS  = 0xB,
    TMAG5273_SLEEPTIME_20000MS = 0xC
} TMAG5273_SleepTime_t;


/*------------------- SENSOR_CONFIG_2 ---------------------------------------*/
/* Number of threshold crossings before the interrupt is asserted */
typedef enum
{
    TMAG5273_THRX_COUNT_1 = 0,
    TMAG5273_THRX_COUNT_4 = 1
} TMAG5273_THRX_Count_t;

/* Selects the direction of threshold check. This bit is ignored when */
typedef enum
{
    TMAG5273_MAG_THR_ABOVE = 0,
    TMAG5273_MAG_THR_BELOW = 1
} TMAG5273_MagneticThresholdDirection_t;

/* Selects the axis for magnitude gain correction value entered in
MAG_GAIN_CONFIG register */
typedef enum
{
    TMAG5273_MAG_GAIN_FIRST_CHANNEL  = 0,
    TMAG5273_MAG_GAIN_SECOND_CHANNEL = 1
} TMAG5273_MagneticGainChannel_t;

/* Enables angle calculation, magnetic gain, and offset corrections
between two selected magnetic channels */
typedef enum
{
    TMAG5273_ANGLE_DISABLED = 0,
    TMAG5273_ANGLE_XY       = 1,
    TMAG5273_ANGLE_YZ       = 2,
    TMAG5273_ANGLE_XZ       = 3
} TMAG5273_AngleMode_t;

/* Selects the magnetic range for X and Y axes */
typedef enum
{
    TMAG5273_XY_RANGE_40MT = 0,
    TMAG5273_XY_RANGE_80MT = 1

} TMAG5273_XY_Range_t;

/*Select the Z axis magnetic range from 2 different options */
typedef enum
{
    TMAG5273_Z_RANGE_40MT = 0,
    TMAG5273_Z_RANGE_80MT = 1
} TMAG5273_Z_Range_t;


/*------------------- T_CONFIG -----------------------------------------------*/

/* Enables data acquisition of the temperature channel */
typedef enum
{
    TMAG5273_T_CH_DISABLE = 0,
    TMAG5273_T_CH_ENABLE  = 1

} TMAG5273_TempChannel_Enable_t;

/*------------------- INT_CONFIG -----------------------------------------------*/
/* Enable interrupt response on conversion complete */
typedef enum
{
    TMAG5273_RSLT_INT_DISABLE = 0,
    TMAG5273_RSLT_INT_ENABLE  = 1
} TMAG5273_ResultInterrupt_t;

/* Enable interrupt response on a predefined threshold cross. */
typedef enum
{
    TMAG5273_THRSLD_INT_DISABLE = 0,
    TMAG5273_THRSLD_INT_ENABLE  = 1
} TMAG5273_ThresholdInterrupt_t;

/* INT interrupt latched or pulsed */
typedef enum
{
    TMAG5273_INT_LATCHED = 0,
    TMAG5273_INT_PULSE   = 1
} TMAG5273_InterruptState_t;

/* Interrupt mode select. */
typedef enum
{
    TMAG5273_INT_MODE_NONE         = 0,
    TMAG5273_INT_MODE_INT          = 1,
    TMAG5273_INT_MODE_INT_I2C_BUSY = 2,
    TMAG5273_INT_MODE_SCL          = 3,
    TMAG5273_INT_MODE_SCL_I2C_BUSY = 4
} TMAG5273_InterruptMode_t;

/* Mask INT pin when INT connected to GND */
typedef enum
{
    TMAG5273_MASK_INTB_DISABLE = 0,
    TMAG5273_MASK_INTB_ENABLE  = 1
} TMAG5273_MaskINTB_t;

/*------------------- I2C_ADDRESS -------------------------------------------*/

/* Enables updating the I2C address */
typedef enum
{
    TMAG5273_I2C_ADDR_UPDATE_DISABLE = 0,
    TMAG5273_I2C_ADDR_UPDATE_ENABLE  = 1

} TMAG5273_I2CAddressUpdate_t;


/*----------------------------------------------------------
 * SENSOR STRUCT CONFIGURATION INIT
 *----------------------------------------------------------*/
typedef struct
{
    /* DEVICE_CONFIG_1 (0x00) */
    TMAG5273_CRC_Enable_t CRC_Enabled;
    TMAG5273_TempCompensation_t TempCompensation;
    TMAG5273_Averaging_t Averaging;
    TMAG5273_I2CReadMode_t I2C_ReadMode;

    /* DEVICE_CONFIG_2 (0x01) */
    TMAG5273_THR_HYST_t ThresholdHysteresis;
    TMAG5273_LP_LN_t LP_LN;
    TMAG5273_I2C_GLITCH_FILTER_t I2C_GlitchFilter;
    TMAG5273_TriggerMode_t TriggerMode;
    TMAG5273_OperatingMode_t OperatingMode;

    /* SENSOR_CONFIG_1 (0x02) */
    TMAG5273_MagneticChannels_t MagneticChannels;
    TMAG5273_SleepTime_t SleepTime;

    /* SENSOR_CONFIG_2 (0x03) */
    TMAG5273_THRX_Count_t ThresholdCrossingCount;
    TMAG5273_MagneticThresholdDirection_t MagneticThresholdDirection;
    TMAG5273_MagneticGainChannel_t MagneticGainChannel;
    TMAG5273_AngleMode_t AngleMode;
    TMAG5273_XY_Range_t XY_Range;
    TMAG5273_Z_Range_t Z_Range;

    /* X_THR_CONFIG (0x04) */
    int8_t X_Threshold;

    /* Y_THR_CONFIG (0x05) */
    int8_t Y_Threshold;

    /* Z_THR_CONFIG (0x06) */
    int8_t Z_Threshold;

    /* T_CONFIG (0x07) */
    uint8_t TemperatureThreshold;
    TMAG5273_TempChannel_Enable_t TemperatureChannel;

    /* INT_CONFIG_1 (0x08) */
    TMAG5273_ResultInterrupt_t ResultInterrupt;
    TMAG5273_ThresholdInterrupt_t ThresholdInterrupt;
    TMAG5273_InterruptState_t InterruptState;
    TMAG5273_InterruptMode_t InterruptMode;
    TMAG5273_MaskINTB_t MaskINTB;

    /* MAG_GAIN_CONFIG (0x09) */
    uint8_t MagneticGain;

    /* MAG_OFFSET_CONFIG_1 (0x0A) */
    int8_t MagneticOffsetFirst;

    /* MAG_OFFSET_CONFIG_2 (0x0B) */
    int8_t MagneticOffsetSecond;

    /* I2C_ADDRESS (0x0C) */
    uint8_t I2C_Address;
    TMAG5273_I2CAddressUpdate_t I2C_AddressUpdate;

} TMAG5273_Init_t;


/*----------------------------------------------------------
 * I2C INTERFACE CONFIGURATION
 *----------------------------------------------------------*/

typedef struct
{
    I2C_HandleTypeDef *I2C_Handle;

    /* 7-bit address, without HAL shift */

    uint8_t Address;

    uint32_t Timeout;

} TMAG5273_Interface_t;


/*-----------------------------------------------------------------------------
 * DEVICE INFORMATION
 *---------------------------------------------------------------------------*/

typedef struct
{
    uint8_t DeviceID;
    uint8_t ManufacturerID_LSB;
    uint8_t ManufacturerID_MSB;

} TMAG5273_DeviceInfo_t;


/*----------------------------------------------------------
 * SENSOR DATA
 *----------------------------------------------------------*/

typedef struct
{
	/* RAW values */
	int16_t x_Raw;
	int16_t y_Raw;
	int16_t z_Raw;

	int16_t Temperature_Raw;

    /* Conversion value */
    float x_mT;
    float y_mT;
    float z_mT;

    float Temperature_Celsius;

    /* Device status */
    uint8_t ConversionStatus;
    uint8_t DeviceStatus;

} TMAG5273_Data_t;


/*-----------------------------------------------------------------------------
 * DEVICE HANDLE
 *---------------------------------------------------------------------------*/

typedef struct
{
    /* I2C interface */
	TMAG5273_Interface_t Interface;

    /* Device configuration */
    TMAG5273_Init_t Init;

    /* Device identification */
    TMAG5273_DeviceInfo_t DeviceInfo;

    /* Device data */
    TMAG5273_Data_t Data;

    /* Initialization status */
    bool Initialized;

} TMAG5273_Handle_t;


/*----------------------------------------------------------
 * PUBLIC FUNCTIONS
 *----------------------------------------------------------*/

/* Configuration defaults */
void TMAG5273_GetDefaultConfig(TMAG5273_Handle_t *config);

/* Initialization */
TMAG5273_Status_t TMAG5273_Init(TMAG5273_Handle_t *htmag);

TMAG5273_Status_t TMAG5273_ReadData(TMAG5273_Handle_t *htmag);

/* Configuration */

/* Convert temperature in ºC */
float TMAG5273_ConvertTemperature(int16_t raw);

/* Convert magnetic raw in mT */
float TMAG5273_ConvertMagnetic(int16_t raw, float range);



#ifdef __cplusplus
}
#endif

#endif /* TMAG5273_H */
