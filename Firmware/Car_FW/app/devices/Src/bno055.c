#include "../devices/Inc/bno055.h"


static void bno055_delay_ms(uint8_t systemClock_MHz, uint32_t ms)
{
	for(volatile uint32_t i = 0; i < ms * systemClock_MHz * 100; i++);
}


bno055_status_t bno055_read8(bno055_t *dev, uint8_t reg, uint8_t *val)
{
    I2C_readReg(dev->pI2Cx, dev->dev_addr, reg, val, 1);
    return BNO055_OK;
}

bno055_status_t bno055_write8(bno055_t *dev, uint8_t reg, uint8_t val)
{
    I2C_writeReg8(dev->pI2Cx, dev->dev_addr, reg, val);
    return BNO055_OK;
}

bno055_status_t bno055_readlen(bno055_t *dev, uint8_t reg, uint8_t *buf, uint16_t len)
{
    I2C_readReg(dev->pI2Cx, dev->dev_addr, reg, buf, (uint8_t)len);
    return BNO055_OK;
}

bno055_status_t bno055_set_page(bno055_t *dev, uint8_t page)
{
    if (dev->current_page != page) {
        bno055_write8(dev, BNO055_REG_PAGE_ID, page);
        dev->current_page = page;
    }
    return BNO055_OK;
}

bno055_status_t bno055_set_opr_mode(bno055_t *dev, bno055_opr_mode_t mode)
{
    bno055_write8(dev, BNO055_REG_OPR_MODE, mode);
    bno055_delay_ms(USER_SYSTEM_CLOCK_IN_MHZ, 30); //	Wait for BNO055 to change mode (30ms according to BNO055 datasheet)
    return BNO055_OK;
}

bno055_status_t bno055_set_power_mode(bno055_t *dev, bno055_power_mode_t mode)
{
    bno055_write8(dev, BNO055_REG_PWR_MODE, mode);
    bno055_delay_ms(USER_SYSTEM_CLOCK_IN_MHZ, 10);
    return BNO055_OK;
}

bno055_status_t bno055_init(bno055_t *dev, I2C_RegDef_t *pI2Cx, uint8_t dev_addr)
{
    dev->pI2Cx = pI2Cx;
    dev->dev_addr = dev_addr; // 7-bit address (0x28)
    dev->current_page = 0;

    uint8_t chip_id = 0;
    bno055_read8(dev, BNO055_REG_CHIP_ID, &chip_id);

    if (chip_id != BNO055_CHIP_ID_VALUE) {
        return BNO055_ERROR;
    }

    bno055_set_opr_mode(dev, BNO055_OPR_MODE_CONFIG);
    bno055_set_page(dev, BNO055_PAGE0);

    bno055_write8(dev, BNO055_REG_SYS_TRIGGER, 0x20);
    bno055_delay_ms(USER_SYSTEM_CLOCK_IN_MHZ, 650); // Chờ BNO055 reboot xong

    bno055_set_power_mode(dev, BNO055_POWER_NORMAL);

    bno055_write8(dev, BNO055_REG_UNIT_SEL, 0x00);

    bno055_set_opr_mode(dev, BNO055_OPR_MODE_NDOF);

    return BNO055_OK;
}

bno055_status_t bno055_read_euler_f(bno055_t *dev, bno055_euler_f_t *e)
{
    uint8_t buffer[6];
    bno055_readlen(dev, BNO055_REG_EUL_HEADING_LSB, buffer, 6);

    int16_t h_raw = (int16_t)(((uint16_t)buffer[1] << 8) | buffer[0]);
    int16_t r_raw = (int16_t)(((uint16_t)buffer[3] << 8) | buffer[2]);
    int16_t p_raw = (int16_t)(((uint16_t)buffer[5] << 8) | buffer[4]);

    // LSB scale cho Euler Deg là 1/16
    e->heading = (float)h_raw / 16.0f;
    e->roll    = (float)r_raw / 16.0f;
    e->pitch   = (float)p_raw / 16.0f;

    return BNO055_OK;
}

bno055_status_t bno055_read_acc_f(bno055_t *dev, bno055_vec3f_t *v)
{
    uint8_t buffer[6];
    bno055_readlen(dev, BNO055_REG_ACC_DATA_X_LSB, buffer, 6);

    int16_t x_raw = (int16_t)(((uint16_t)buffer[1] << 8) | buffer[0]);
    int16_t y_raw = (int16_t)(((uint16_t)buffer[3] << 8) | buffer[2]);
    int16_t z_raw = (int16_t)(((uint16_t)buffer[5] << 8) | buffer[4]);

    // LSB scale cho Accel m/s^2 là 100
    v->x = (float)x_raw / 100.0f;
    v->y = (float)y_raw / 100.0f;
    v->z = (float)z_raw / 100.0f;

    return BNO055_OK;
}

bno055_status_t bno055_read_gyr_f(bno055_t *dev, bno055_vec3f_t *v)
{
    uint8_t buffer[6];
    bno055_readlen(dev, BNO055_REG_GYR_DATA_X_LSB, buffer, 6);

    int16_t x_raw = (int16_t)(((uint16_t)buffer[1] << 8) | buffer[0]);
    int16_t y_raw = (int16_t)(((uint16_t)buffer[3] << 8) | buffer[2]);
    int16_t z_raw = (int16_t)(((uint16_t)buffer[5] << 8) | buffer[4]);

    // Scale Gyro dps = 16.0 LSB/dps -> chuyển đổi sang rad/s
    v->x = ((float)x_raw / 16.0f) * (3.14159265f / 180.0f);
    v->y = ((float)y_raw / 16.0f) * (3.14159265f / 180.0f);
    v->z = ((float)z_raw / 16.0f) * (3.14159265f / 180.0f);

    return BNO055_OK;
}

bno055_status_t bno055_read_quat_f(bno055_t *dev, bno055_quat_f_t *q)
{
    uint8_t buffer[8];
    bno055_readlen(dev, BNO055_REG_QUA_DATA_W_LSB, buffer, 8);

    int16_t w_raw = (int16_t)(((uint16_t)buffer[1] << 8) | buffer[0]);
    int16_t x_raw = (int16_t)(((uint16_t)buffer[3] << 8) | buffer[2]);
    int16_t y_raw = (int16_t)(((uint16_t)buffer[5] << 8) | buffer[4]);
    int16_t z_raw = (int16_t)(((uint16_t)buffer[7] << 8) | buffer[6]);

    // Scale Quaternion = 16384 LSB (2^14)
    q->w = (float)w_raw / 16384.0f;
    q->x = (float)x_raw / 16384.0f;
    q->y = (float)y_raw / 16384.0f;
    q->z = (float)z_raw / 16384.0f;

    return BNO055_OK;
}

bno055_status_t bno055_read_calib_status(bno055_t *dev, bno055_calib_status_t *calib)
{
    uint8_t stat = 0;
    bno055_read8(dev, BNO055_REG_CALIB_STAT, &stat);

    calib->sys   = (stat >> 6) & 0x03;
    calib->gyro  = (stat >> 4) & 0x03;
    calib->accel = (stat >> 2) & 0x03;
    calib->mag   = stat & 0x03;

    return BNO055_OK;
}
