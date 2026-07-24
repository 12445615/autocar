#include "hw_imu660rb.h"
#include "ti/driverlib/m0p/dl_core.h"

#define IMU660RB_ADDR_LOW        (0x6AU)
#define IMU660RB_ADDR_HIGH       (0x6BU)
#define IMU660RB_WHO_AM_I        (0x0FU)
#define IMU660RB_WHO_AM_I_VALUE  (0x6BU)

#define IMU660RB_INT1_CTRL       (0x0DU)
#define IMU660RB_CTRL1_XL        (0x10U)
#define IMU660RB_CTRL2_G         (0x11U)
#define IMU660RB_CTRL3_C         (0x12U)
#define IMU660RB_CTRL4_C         (0x13U)
#define IMU660RB_CTRL5_C         (0x14U)
#define IMU660RB_CTRL6_C         (0x15U)
#define IMU660RB_CTRL7_G         (0x16U)
#define IMU660RB_CTRL9_XL        (0x18U)
#define IMU660RB_OUTX_L_G        (0x22U)
#define IMU660RB_OUTX_L_A        (0x28U)

#define IMU660RB_ACC_SAMPLE      (0x3CU)   /* +/-8g */
#define IMU660RB_GYRO_SAMPLE     (0x54U)   /* +/-500dps */
#define IMU660RB_GYRO_FACTOR     (57.1f)
#define IMU660RB_CALIB_SAMPLES   (300U)
#define IMU660RB_I2C_TIMEOUT     (20000U)
#define IMU660RB_GYRO_LPF_A      (0.80f)
#define IMU660RB_GYRO_LPF_B      (0.20f)
#define IMU660RB_GYRO_DEADBAND   (0.8f)

volatile int16_t imu660rb_acc_x = 0;
volatile int16_t imu660rb_acc_y = 0;
volatile int16_t imu660rb_acc_z = 0;
volatile int16_t imu660rb_gyro_x = 0;
volatile int16_t imu660rb_gyro_y = 0;
volatile int16_t imu660rb_gyro_z = 0;
volatile uint32_t imu660rb_update_count = 0;
volatile uint8_t imu660rb_online = 0;

static uint8_t imu660rb_addr = IMU660RB_ADDR_HIGH;
static float imu660rb_gyro_z_offset = 0.0f;
static float imu660rb_gyro_z_dps = 0.0f;
static float imu660rb_yaw_angle = 0.0f;

static void imu660rb_delay_ms(uint32_t ms)
{
    while (ms-- != 0U) {
        delay_cycles(CPUCLK_FREQ / 1000U);
    }
}

static bool imu660rb_wait_idle(void)
{
    uint32_t timeout = IMU660RB_I2C_TIMEOUT;
    while ((DL_I2C_getControllerStatus(I2C_0_INST) & DL_I2C_CONTROLLER_STATUS_IDLE) == 0U) {
        if (timeout-- == 0U) {
            return false;
        }
    }
    return true;
}

static bool imu660rb_wait_bus_free(void)
{
    uint32_t timeout = IMU660RB_I2C_TIMEOUT;
    while ((DL_I2C_getControllerStatus(I2C_0_INST) & DL_I2C_CONTROLLER_STATUS_BUSY_BUS) != 0U) {
        if (timeout-- == 0U) {
            return false;
        }
    }
    return ((DL_I2C_getControllerStatus(I2C_0_INST) & DL_I2C_CONTROLLER_STATUS_ERROR) == 0U);
}

static bool imu660rb_write_bytes(const uint8_t *data, uint8_t len)
{
    if ((data == 0) || (len == 0U)) {
        return false;
    }

    if (!imu660rb_wait_idle()) {
        return false;
    }

    DL_I2C_flushControllerTXFIFO(I2C_0_INST);
    DL_I2C_flushControllerRXFIFO(I2C_0_INST);
    DL_I2C_fillControllerTXFIFO(I2C_0_INST, data, len);
    DL_I2C_startControllerTransfer(I2C_0_INST, imu660rb_addr, DL_I2C_CONTROLLER_DIRECTION_TX, len);

    return imu660rb_wait_bus_free();
}

static bool imu660rb_write_reg(uint8_t reg, uint8_t data)
{
    uint8_t tx_buf[2] = {reg, data};
    return imu660rb_write_bytes(tx_buf, 2);
}

static bool imu660rb_read_regs(uint8_t reg, uint8_t *data, uint8_t len)
{
    uint8_t i;

    if ((data == 0) || (len == 0U)) {
        return false;
    }

    if (!imu660rb_write_bytes(&reg, 1)) {
        return false;
    }

    if (!imu660rb_wait_idle()) {
        return false;
    }

    DL_I2C_flushControllerTXFIFO(I2C_0_INST);
    DL_I2C_flushControllerRXFIFO(I2C_0_INST);
    DL_I2C_startControllerTransfer(I2C_0_INST, imu660rb_addr, DL_I2C_CONTROLLER_DIRECTION_RX, len);

    for (i = 0; i < len; i++) {
        uint32_t timeout = IMU660RB_I2C_TIMEOUT;
        while (DL_I2C_isControllerRXFIFOEmpty(I2C_0_INST)) {
            if (timeout-- == 0U) {
                return false;
            }
        }
        data[i] = DL_I2C_receiveControllerData(I2C_0_INST);
    }

    return imu660rb_wait_bus_free();
}

static bool imu660rb_probe_addr(uint8_t addr)
{
    uint8_t id = 0;
    imu660rb_addr = addr;
    if (!imu660rb_read_regs(IMU660RB_WHO_AM_I, &id, 1)) {
        return false;
    }
    return (id == IMU660RB_WHO_AM_I_VALUE);
}

static float imu660rb_wrap_angle(float angle)
{
    while (angle > 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

uint8_t imu660rb_read_id(void)
{
    uint8_t id = 0;
    if (!imu660rb_read_regs(IMU660RB_WHO_AM_I, &id, 1)) {
        return 0;
    }
    return id;
}

uint8_t imu660rb_get_acc(void)
{
    uint8_t dat[6];
    if (!imu660rb_read_regs(IMU660RB_OUTX_L_A, dat, 6)) {
        return IMU660RB_ERROR;
    }

    imu660rb_acc_x = (int16_t)(((uint16_t)dat[1] << 8) | dat[0]);
    imu660rb_acc_y = (int16_t)(((uint16_t)dat[3] << 8) | dat[2]);
    imu660rb_acc_z = (int16_t)(((uint16_t)dat[5] << 8) | dat[4]);
    return IMU660RB_OK;
}

uint8_t imu660rb_get_gyro(void)
{
    uint8_t dat[6];
    if (!imu660rb_read_regs(IMU660RB_OUTX_L_G, dat, 6)) {
        return IMU660RB_ERROR;
    }

    imu660rb_gyro_x = (int16_t)(((uint16_t)dat[1] << 8) | dat[0]);
    imu660rb_gyro_y = (int16_t)(((uint16_t)dat[3] << 8) | dat[2]);
    imu660rb_gyro_z = (int16_t)(((uint16_t)dat[5] << 8) | dat[4]);
    return IMU660RB_OK;
}

float imu660rb_acc_transition(int16_t acc_value)
{
    return (float)acc_value / 4098.0f;
}

float imu660rb_gyro_transition(int16_t gyro_value)
{
    return (float)gyro_value / IMU660RB_GYRO_FACTOR;
}

void imu660rb_calibrate_gyro_z(void)
{
    uint32_t i;
    float sum = 0.0f;
    uint32_t ok_count = 0;

    imu660rb_gyro_z_offset = 0.0f;
    imu660rb_delay_ms(100);
    for (i = 0; i < IMU660RB_CALIB_SAMPLES; i++) {
        if (imu660rb_get_gyro() == IMU660RB_OK) {
            sum += imu660rb_gyro_transition((int16_t)imu660rb_gyro_z);
            ok_count++;
        }
        imu660rb_delay_ms(3);
    }

    if (ok_count != 0U) {
        imu660rb_gyro_z_offset = sum / (float)ok_count;
    }
    imu660rb_gyro_z_dps = 0.0f;
    imu660rb_yaw_angle = 0.0f;
}

uint8_t imu660rb_init(void)
{
    imu660rb_online = 0;

    DL_I2C_setTimerPeriod(I2C_0_INST, 31);   /* about 100kHz with current clock */
    DL_I2C_enableControllerClockStretching(I2C_0_INST);
    DL_I2C_enableController(I2C_0_INST);

    imu660rb_delay_ms(20);

    if (!imu660rb_probe_addr(IMU660RB_ADDR_HIGH)) {
        if (!imu660rb_probe_addr(IMU660RB_ADDR_LOW)) {
            return IMU660RB_ERROR;
        }
    }

    if (!imu660rb_write_reg(IMU660RB_INT1_CTRL, 0x03)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL1_XL, IMU660RB_ACC_SAMPLE)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL2_G, IMU660RB_GYRO_SAMPLE)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL3_C, 0x44)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL4_C, 0x02)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL5_C, 0x00)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL6_C, 0x00)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL7_G, 0x00)) return IMU660RB_ERROR;
    if (!imu660rb_write_reg(IMU660RB_CTRL9_XL, 0x01)) return IMU660RB_ERROR;

    imu660rb_online = 1;
    imu660rb_calibrate_gyro_z();
    return IMU660RB_OK;
}

void imu660rb_update(float dt_sec)
{
    float gyro_z_now;

    if (imu660rb_online == 0U) {
        return;
    }

    if (imu660rb_get_gyro() != IMU660RB_OK) {
        imu660rb_online = 0;
        return;
    }

    gyro_z_now = -(imu660rb_gyro_transition((int16_t)imu660rb_gyro_z) - imu660rb_gyro_z_offset);
    if ((gyro_z_now > -IMU660RB_GYRO_DEADBAND) && (gyro_z_now < IMU660RB_GYRO_DEADBAND)) {
        gyro_z_now = 0.0f;
    }
    imu660rb_gyro_z_dps = imu660rb_gyro_z_dps * IMU660RB_GYRO_LPF_A + gyro_z_now * IMU660RB_GYRO_LPF_B;
    imu660rb_yaw_angle = imu660rb_wrap_angle(imu660rb_yaw_angle + imu660rb_gyro_z_dps * dt_sec);
    imu660rb_update_count++;
}

void imu660rb_update_20ms(void)
{
    imu660rb_update(0.02f);
}

void imu660rb_zero_yaw(void)
{
    imu660rb_yaw_angle = 0.0f;
    imu660rb_gyro_z_dps = 0.0f;
}

float get_660angle(void)
{
    return imu660rb_yaw_angle;
}

float imu660rb_get_gyro_z_dps(void)
{
    return imu660rb_gyro_z_dps;
}


