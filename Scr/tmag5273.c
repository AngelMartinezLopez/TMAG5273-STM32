/*
 * tmag5273.c
 *
 *  Created on: 10 dic 2026
 *      Author: amart
 */

#include "tmag5273.h"

#define TMAG5273_INIT_OFFSET_CONFIG    0x00U
#define TMAG5273_INIT_CONFIG_SIZE      12U

/*----------------------------------------------------------
 * PRIVATE FUNCTIONS
 *----------------------------------------------------------*/
static TMAG5273_Status_t TMAG5273_ReadRegister(TMAG5273_Handle_t *htmag,
		uint8_t reg, uint8_t *data);

static TMAG5273_Status_t TMAG5273_WriteRegisters(
		TMAG5273_Handle_t *htmag,
		uint8_t reg,
		uint8_t *data,
		uint16_t length);

static TMAG5273_Status_t TMAG5273_ReadRegisters(
    TMAG5273_Handle_t *htmag,
    uint8_t reg,
    uint8_t *data,
    uint16_t length);

static TMAG5273_Status_t TMAG5273_ApplyConfig(
    TMAG5273_Handle_t *htmag);

/*----------------------------------------------------------
 * PUBLIC FUNCTIONS
 *----------------------------------------------------------*/
void TMAG5273_GetDefaultConfig(TMAG5273_Handle_t *htmag)
{
	 if (htmag == NULL)
	        return;

	    /* I2C interface */
	    htmag->Interface.Address = TMAG5273_DEFAULT_ADDRESS;
	    htmag->Interface.Timeout = 150U;

	    /* DEVICE_CONFIG_1 */
	    htmag->Init.CRC_Enabled = TMAG5273_CRC_DISABLED;
	    htmag->Init.TempCompensation = TMAG5273_TEMPCO_NO_COMPENSATION;
	    htmag->Init.Averaging = TMAG5273_CONV_AVG_1X;
	    htmag->Init.I2C_ReadMode = TMAG5273_I2C_RD_STANDARD;

	    /* DEVICE_CONFIG_2 */
	    htmag->Init.ThresholdHysteresis = TMAG5273_THR_HYST_COMPLEMENT;
	    htmag->Init.LP_LN = TMAG5273_LP_LOW_NOISE;
	    htmag->Init.I2C_GlitchFilter = TMAG5273_I2C_GLITCH_FILTER_ON;
	    htmag->Init.TriggerMode = TMAG5273_TRIGGER_I2C;
	    htmag->Init.OperatingMode = TMAG5273_MODE_CONTINUOUS;

	    /* SENSOR_CONFIG_1 */
	    htmag->Init.MagneticChannels = TMAG5273_MAG_CH_XYZ;
	    htmag->Init.SleepTime = TMAG5273_SLEEPTIME_1MS;

	    /* SENSOR_CONFIG_2 */
	    htmag->Init.ThresholdCrossingCount = TMAG5273_THRX_COUNT_1;
	    htmag->Init.MagneticThresholdDirection = TMAG5273_MAG_THR_ABOVE;
	    htmag->Init.MagneticGainChannel = TMAG5273_MAG_GAIN_FIRST_CHANNEL;
	    htmag->Init.AngleMode = TMAG5273_ANGLE_DISABLED;
	    htmag->Init.XY_Range = TMAG5273_XY_RANGE_40MT;
	    htmag->Init.Z_Range = TMAG5273_Z_RANGE_40MT;

	    /* Thresholds */
	    htmag->Init.X_Threshold = 0;
	    htmag->Init.Y_Threshold = 0;
	    htmag->Init.Z_Threshold = 0;

	    /* T_CONFIG */
	    htmag->Init.TemperatureThreshold = 0U;
	    htmag->Init.TemperatureChannel = TMAG5273_T_CH_ENABLE;

	    /* INT_CONFIG_1 */
	    htmag->Init.ResultInterrupt = TMAG5273_RSLT_INT_DISABLE;
	    htmag->Init.ThresholdInterrupt = TMAG5273_THRSLD_INT_DISABLE;
	    htmag->Init.InterruptState = TMAG5273_INT_LATCHED;
	    htmag->Init.InterruptMode = TMAG5273_INT_MODE_NONE;
	    htmag->Init.MaskINTB = TMAG5273_MASK_INTB_DISABLE;

	    /* MAG_GAIN_CONFIG */
	    htmag->Init.MagneticGain = 0U;

	    /* MAG_OFFSET_CONFIG_1/2 */
	    htmag->Init.MagneticOffsetFirst = 0;
	    htmag->Init.MagneticOffsetSecond = 0;

	    /* I2C_ADDRESS */
	    htmag->Init.I2C_Address = TMAG5273_DEFAULT_ADDRESS;
	    htmag->Init.I2C_AddressUpdate = TMAG5273_I2C_ADDR_UPDATE_DISABLE;

	    htmag->Initialized = false;
}

TMAG5273_Status_t TMAG5273_Init(TMAG5273_Handle_t *htmag) {

	TMAG5273_Status_t status;

	/* Validate handle */
	if (htmag == NULL) {
		return TMAG5273_ERROR_PARAM;
	}

	/* Reset initialization status */
	htmag->Initialized = false;

	/* Validate I2C interface */
	if ((htmag->Interface.I2C_Handle == NULL)
			|| (htmag->Interface.Address > 0x7FU)) {
		return TMAG5273_ERROR_PARAM;
	}

	/* 1. Read DEVICE_ID */
	/* Read and verify device identification */
	status = TMAG5273_ReadRegister(htmag,
	TMAG5273_REG_DEVICE_ID, &htmag->DeviceInfo.DeviceID);

	if (status != TMAG5273_OK) {
		return status;
	}

	/* 2. Read MANUFACTURER_ID_LSB */
	status = TMAG5273_ReadRegister(htmag,
	TMAG5273_REG_MANUFACTURER_ID_LSB, &htmag->DeviceInfo.ManufacturerID_LSB);

	if (status != TMAG5273_OK) {
		return status;
	}

	/* 3. Read MANUFACTURER_ID_MSB */
	status = TMAG5273_ReadRegister(htmag,
	TMAG5273_REG_MANUFACTURER_ID_MSB, &htmag->DeviceInfo.ManufacturerID_MSB);

	if (status != TMAG5273_OK) {
		return status;
	}

	if ((htmag->DeviceInfo.ManufacturerID_LSB !=
	     TMAG5273_EXPECTED_MANUFACTURER_LSB) ||
	    (htmag->DeviceInfo.ManufacturerID_MSB !=
	     TMAG5273_EXPECTED_MANUFACTURER_MSB))
	{
	    return TMAG5273_ERROR_ID;
	}

	/* Verify device model */

	if (htmag->DeviceInfo.DeviceID !=
	    TMAG5273_EXPECTED_DEVICE_ID)
	{
	    return TMAG5273_ERROR_ID_MODEL;
	}

	/* Configure device registers */
	/* Apply device configuration */

	status = TMAG5273_ApplyConfig(htmag);

	if (status != TMAG5273_OK)
	{
	    return status;
	}

	/* Initialization completed */
	htmag->Initialized = true;

	return TMAG5273_OK;
}

float TMAG5273_ConvertTemperature(int16_t raw) {
	return TMAG5273_T_SENS_T0 +
			((float) raw - TMAG5273_T_ADC_T0) /
			TMAG5273_T_ADC_RES;
}

float TMAG5273_ConvertMagnetic(int16_t raw, float range) {
	return ((float) raw / 32768.0f) * range;
}

TMAG5273_Status_t TMAG5273_ReadData(TMAG5273_Handle_t *htmag)
{
    TMAG5273_Status_t status;
    uint8_t raw[8];

    if (htmag == NULL)
        return TMAG5273_ERROR_PARAM;

    if (!htmag->Initialized)
        return TMAG5273_ERROR_NOT_INITIALIZED;

    status = TMAG5273_ReadRegisters(
        htmag,
        TMAG5273_REG_T_MSB_RESULT,
        raw,
        sizeof(raw)
    );

    if (status != TMAG5273_OK)
        return status;

    /* Reconstruct signed 16-bit values */
    uint16_t temp_unsigned =
        ((uint16_t)raw[0] << 8) | raw[1];

    uint16_t x_unsigned =
        ((uint16_t)raw[2] << 8) | raw[3];

    uint16_t y_unsigned =
        ((uint16_t)raw[4] << 8) | raw[5];

    uint16_t z_unsigned =
        ((uint16_t)raw[6] << 8) | raw[7];

    htmag->Data.Temperature_Raw =
        (temp_unsigned & 0x8000U) ?
        (int16_t)((int32_t)temp_unsigned - 65536) :
        (int16_t)temp_unsigned;

    htmag->Data.x_Raw =
        (x_unsigned & 0x8000U) ?
        (int16_t)((int32_t)x_unsigned - 65536) :
        (int16_t)x_unsigned;

    htmag->Data.y_Raw =
        (y_unsigned & 0x8000U) ?
        (int16_t)((int32_t)y_unsigned - 65536) :
        (int16_t)y_unsigned;

    htmag->Data.z_Raw =
        (z_unsigned & 0x8000U) ?
        (int16_t)((int32_t)z_unsigned - 65536) :
        (int16_t)x_unsigned;

    /* Convert measurements */
    htmag->Data.Temperature_Celsius =
        TMAG5273_ConvertTemperature(
            htmag->Data.Temperature_Raw
        );

    htmag->Data.x_mT =
        TMAG5273_ConvertMagnetic(
            htmag->Data.x_Raw,
            40.0f
        );

    htmag->Data.y_mT =
           TMAG5273_ConvertMagnetic(
               htmag->Data.y_Raw,
               40.0f
           );

    htmag->Data.z_mT =
           TMAG5273_ConvertMagnetic(
               htmag->Data.z_Raw,
               40.0f
           );

    return TMAG5273_OK;
}

static TMAG5273_Status_t TMAG5273_ReadRegister(
		TMAG5273_Handle_t *htmag,
		uint8_t reg, uint8_t *data)
{
	if ((htmag == NULL) || (data == NULL)
			|| (htmag->Interface.I2C_Handle == NULL)) {
		return TMAG5273_ERROR_PARAM;
	}

	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Read(
			htmag->Interface.I2C_Handle,
			(uint16_t) (htmag->Interface.Address << 1),
			reg,
			I2C_MEMADD_SIZE_8BIT,
			data,
			1U,
			htmag->Interface.Timeout);

	if (status != HAL_OK) {
		if (status == HAL_TIMEOUT)
			return TMAG5273_ERROR_TIMEOUT;
		if (status == HAL_BUSY)
			return TMAG5273_ERROR_BUSY;

		return TMAG5273_ERROR_I2C;
	}

	return TMAG5273_OK;
}

static TMAG5273_Status_t TMAG5273_WriteRegisters(
		TMAG5273_Handle_t *htmag,
		uint8_t reg,
		uint8_t *data,
		uint16_t length)
{
	if ((htmag == NULL) || (htmag->Interface.I2C_Handle == NULL)) {
		return TMAG5273_ERROR_PARAM;
	}

	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Write(
			htmag->Interface.I2C_Handle,
			(uint16_t) (htmag->Interface.Address << 1),
			reg,
			I2C_MEMADD_SIZE_8BIT,
			data,
			length,
			htmag->Interface.Timeout);

	if (status != HAL_OK) {
		if (status == HAL_TIMEOUT)
			return TMAG5273_ERROR_TIMEOUT;

		return TMAG5273_ERROR_I2C;
	}

	return TMAG5273_OK;
}

static TMAG5273_Status_t TMAG5273_ReadRegisters(
    TMAG5273_Handle_t *htmag,
    uint8_t reg,
    uint8_t *data,
    uint16_t length)
{
	if ((htmag == NULL) ||
		(data == NULL)  ||
		(length == 0U)  ||
		(htmag->Interface.I2C_Handle == NULL))
	{
		return TMAG5273_ERROR_PARAM;
	}

	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Read(
	    htmag->Interface.I2C_Handle,
	    (uint16_t)(htmag->Interface.Address << 1),
	    reg,
	    I2C_MEMADD_SIZE_8BIT,
	    data,
	    length,
	    htmag->Interface.Timeout
	);

	if (status != HAL_OK) {
		if (status == HAL_TIMEOUT)
		return TMAG5273_ERROR_TIMEOUT;
		if (status == HAL_BUSY)
		return TMAG5273_ERROR_BUSY;

		return TMAG5273_ERROR_I2C;
	}

	return TMAG5273_OK;
}

/*----------------------------------------------------------
 * WRITE CONFIG REGISTERS
 *----------------------------------------------------------*/
static TMAG5273_Status_t TMAG5273_ApplyConfig(
    TMAG5273_Handle_t *htmag)
{
    TMAG5273_Status_t status;

    uint8_t config_buffer[12] = {0U};

    /* DEVICE_CONFIG_1 - 0x00 */
    config_buffer[0] |= ((uint8_t)htmag->Init.CRC_Enabled << 7);
    config_buffer[0] |= ((uint8_t)htmag->Init.TempCompensation << 5);
    config_buffer[0] |= ((uint8_t)htmag->Init.Averaging << 2);
    config_buffer[0] |= (uint8_t)htmag->Init.I2C_ReadMode;

    /* DEVICE_CONFIG_2 - 0x01 */
    config_buffer[1] |= ((uint8_t)htmag->Init.ThresholdHysteresis << 5);
    config_buffer[1] |= ((uint8_t)htmag->Init.LP_LN << 4);
    config_buffer[1] |= ((uint8_t)htmag->Init.I2C_GlitchFilter << 3);
    config_buffer[1] |= ((uint8_t)htmag->Init.TriggerMode << 2);
    config_buffer[1] |= (uint8_t)htmag->Init.OperatingMode;

    /* SENSOR_CONFIG_1 - 0x02 */
    config_buffer[2] |= ((uint8_t)htmag->Init.MagneticChannels << 4);
    config_buffer[2] |= (uint8_t)htmag->Init.SleepTime;

    /* SENSOR_CONFIG_2 - 0x03 */
    config_buffer[3] |= ((uint8_t)htmag->Init.ThresholdCrossingCount << 6);
    config_buffer[3] |= ((uint8_t)htmag->Init.MagneticThresholdDirection << 5);
    config_buffer[3] |= ((uint8_t)htmag->Init.MagneticGainChannel << 4);
    config_buffer[3] |= ((uint8_t)htmag->Init.AngleMode << 2);
    config_buffer[3] |= ((uint8_t)htmag->Init.XY_Range << 1);
    config_buffer[3] |=  (uint8_t)htmag->Init.Z_Range;

    /* X_THR_CONFIG - 0x04 */
    config_buffer[4] = (uint8_t)htmag->Init.X_Threshold;

    /* Y_THR_CONFIG - 0x05 */
    config_buffer[5] = (uint8_t)htmag->Init.Y_Threshold;

    /* Z_THR_CONFIG - 0x06 */
    config_buffer[6] = (uint8_t)htmag->Init.Z_Threshold;

    /* T_CONFIG - 0x07 */
    config_buffer[7] |= ((uint8_t)htmag->Init.TemperatureThreshold << 1);
    config_buffer[7] |= (uint8_t)htmag->Init.TemperatureChannel;

    /* INT_CONFIG_1 - 0x08 */
    config_buffer[8] |= ((uint8_t)htmag->Init.ResultInterrupt << 7);
    config_buffer[8] |= ((uint8_t)htmag->Init.ThresholdInterrupt << 6);
    config_buffer[8] |= ((uint8_t)htmag->Init.InterruptState << 5);
    config_buffer[8] |= ((uint8_t)htmag->Init.InterruptMode << 2);
    config_buffer[8] |= (uint8_t)htmag->Init.MaskINTB;

    /* MAG_GAIN_CONFIG - 0x09 */
    config_buffer[9] = htmag->Init.MagneticGain;

    /* MAG_OFFSET_CONFIG_1 - 0x0A */
    config_buffer[10] = (uint8_t)htmag->Init.MagneticOffsetFirst;

    /* MAG_OFFSET_CONFIG_2 - 0x0B */
    config_buffer[11] = (uint8_t)htmag->Init.MagneticOffsetSecond;

    /* Write REGISTERS CONFIG */

    status = TMAG5273_WriteRegisters(
        htmag,
		TMAG5273_INIT_OFFSET_CONFIG,
		config_buffer,
		TMAG5273_INIT_CONFIG_SIZE);

    if (status != TMAG5273_OK)
        return status;

    return TMAG5273_OK;
}
