#include "tc74.h"

#define TC74_REG_TEMP  (0x00u)

/*
 * Ghi chú:
 * - Driver được viết tối giản để minh hoạ SIL.
 * - Toàn bộ truy cập I2C đi qua i2c_if_t.
 * - Trên target: i2c_if_t trỏ tới HAL thật (STM32/NXP).
 * - Trên host (SIL): i2c_if_t trỏ tới mock để mô phỏng dữ liệu.
 */

void tc74_init(tc74_t *dev, i2c_if_t i2c, uint8_t dev_addr)
{
    if (!dev) return;
    dev->i2c      = i2c;
    dev->dev_addr = dev_addr;
}

bool tc74_read_temp_c(const tc74_t *dev, int8_t *out_temp_c)
{
    uint8_t raw = 0;

    if (!dev || !out_temp_c) return false;
    if (!dev->i2c.read_reg_u8) return false;

    if (!dev->i2c.read_reg_u8(dev->i2c.ctx, dev->dev_addr, TC74_REG_TEMP, &raw))
        return false;

    // TC74 trả về nhiệt độ dạng signed 8-bit (đơn vị °C)
    *out_temp_c = (int8_t)raw;
    return true;
}
