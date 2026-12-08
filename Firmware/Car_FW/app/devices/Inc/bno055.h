/*
 * bno055.h
 *
 *  Created on: Oct 19, 2026
 *      Author: Quan
 */

#ifndef BNO055_H_
#define BNO055_H_


#include "../drivers/Inc/stm32f103xx.h"
#include "../drivers/Inc/stm32f103xx_i2c_driver.h"
#include "../Inc/user_define.h"

/* Mã trạng thái hàm */
typedef enum {
    BNO055_OK    = 0,
    BNO055_ERROR = 1
} bno055_status_t;

/* Cấu trúc quản lý thiết bị BNO055 Bare-Metal */
typedef struct {
    I2C_RegDef_t *pI2Cx;  // Con trỏ tới ngoại vi I2C (I2C1 hoặc I2C2)
    uint8_t dev_addr;     // 7-bit address (0x28 or 0x29)
    uint8_t current_page; // Page hiện tại (0x00 hoặc 0x01)
} bno055_t;

/* --- Các thanh ghi chính (Page 0) --- */
#define BNO055_REG_CHIP_ID          0x00
#define BNO055_REG_PAGE_ID          0x07
#define BNO055_REG_ACC_DATA_X_LSB   0x08
#define BNO055_REG_MAG_DATA_X_LSB   0x0E
#define BNO055_REG_GYR_DATA_X_LSB   0x14
#define BNO055_REG_EUL_HEADING_LSB  0x1A
#define BNO055_REG_QUA_DATA_W_LSB   0x20
#define BNO055_REG_LIA_DATA_X_LSB   0x28
#define BNO055_REG_GRV_DATA_X_LSB   0x2E
#define BNO055_REG_TEMP             0x34
#define BNO055_REG_CALIB_STAT       0x35
#define BNO055_REG_UNIT_SEL         0x3B
#define BNO055_REG_OPR_MODE         0x3D
#define BNO055_REG_PWR_MODE         0x3E
#define BNO055_REG_SYS_TRIGGER      0x3F
#define BNO055_REG_AXIS_MAP_CONFIG  0x41
#define BNO055_REG_AXIS_MAP_SIGN    0x42
#define BNO055_REG_OFFSET_START     0x55

/* --- Các thanh ghi Page 1 --- */
#define BNO055_PAGE1                0x01
#define BNO055_PAGE0                0x00
#define BNO055_REG_ACC_CONFIG       0x08
#define BNO055_REG_MAG_CONFIG       0x09
#define BNO055_REG_GYR_CONFIG0      0x0A
#define BNO055_REG_GYR_CONFIG1      0x0B

/* --- ID mặc định và Địa chỉ I2C 7-bit --- */
#define BNO055_CHIP_ID_VALUE        0xA0
#define BNO055_I2C_ADDR_LO          0x28  // Pin COM3 = LOW
#define BNO055_I2C_ADDR_HI          0x29  // Pin COM3 = HIGH

/* --- Power mode --- */
typedef enum {
    BNO055_POWER_NORMAL    = 0x00,
    BNO055_POWER_LOWPOWER  = 0x01,
    BNO055_POWER_SUSPEND   = 0x02
} bno055_power_mode_t;

/* --- Operation mode --- */
typedef enum {
    BNO055_OPR_MODE_CONFIG      = 0x00,
    BNO055_OPR_MODE_ACCONLY     = 0x01,
    BNO055_OPR_MODE_MAGONLY     = 0x02,
    BNO055_OPR_MODE_GYRONLY     = 0x03,
    BNO055_OPR_MODE_ACCMAG      = 0x04,
    BNO055_OPR_MODE_ACCGYR      = 0x05,
    BNO055_OPR_MODE_MAGGYR      = 0x06,
    BNO055_OPR_MODE_AMG         = 0x07,
    BNO055_OPR_MODE_IMU         = 0x08,
    BNO055_OPR_MODE_COMPASS     = 0x09,
    BNO055_OPR_MODE_M4G         = 0x0A,
    BNO055_OPR_MODE_NDOF_FMC    = 0x0B,
    BNO055_OPR_MODE_NDOF        = 0x0C
} bno055_opr_mode_t;

/* --- Cấu trúc dữ liệu --- */
typedef struct {
    int16_t x, y, z;
} bno055_vec3i16_t;

typedef struct {
    float x, y, z;
} bno055_vec3f_t;

typedef struct {
    int16_t w, x, y, z;
} bno055_quat_i16_t;

typedef struct {
    float w, x, y, z;
} bno055_quat_f_t;

typedef struct {
    int16_t heading, roll, pitch;
} bno055_euler_i16_t;

typedef struct {
    float heading, roll, pitch;
} bno055_euler_f_t;

typedef struct {
    uint8_t sys, gyro, accel, mag;
} bno055_calib_status_t;

/* --- Các hàm API Bare-Metal --- */
bno055_status_t bno055_init(bno055_t *dev, I2C_RegDef_t *pI2Cx, uint8_t dev_addr);
bno055_status_t bno055_write8(bno055_t *dev, uint8_t reg, uint8_t val);
bno055_status_t bno055_read8(bno055_t *dev, uint8_t reg, uint8_t *val);
bno055_status_t bno055_readlen(bno055_t *dev, uint8_t reg, uint8_t *buf, uint16_t len);
bno055_status_t bno055_set_page(bno055_t *dev, uint8_t page);

bno055_status_t bno055_set_opr_mode(bno055_t *dev, bno055_opr_mode_t mode);
bno055_status_t bno055_set_power_mode(bno055_t *dev, bno055_power_mode_t mode);

/* Đọc dữ liệu cảm biến */
bno055_status_t bno055_read_euler_f(bno055_t *dev, bno055_euler_f_t *e);
bno055_status_t bno055_read_acc_f(bno055_t *dev, bno055_vec3f_t *v);
bno055_status_t bno055_read_gyr_f(bno055_t *dev, bno055_vec3f_t *v);
bno055_status_t bno055_read_quat_f(bno055_t *dev, bno055_quat_f_t *q);
bno055_status_t bno055_read_calib_status(bno055_t *dev, bno055_calib_status_t *calib);


#endif /* BNO055_H_ */
