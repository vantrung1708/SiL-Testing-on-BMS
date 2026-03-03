#include "i2c_if.h"
#include "stm32fxxx_hal.h"   // thay bằng header phù hợp

typedef struct
{
    I2C_HandleTypeDef *hi2c;
    uint32_t timeout_ms;
} i2c_stm32_ctx_t;

static bool stm32_read_reg_u8(void *ctx, uint8_t dev_addr, uint8_t reg_addr, uint8_t *out)
{
    i2c_stm32_ctx_t *c = (i2c_stm32_ctx_t*)ctx;
    if (!c || !c->hi2c || !out) return false;

    HAL_StatusTypeDef st = HAL_I2C_Mem_Read(
        c->hi2c,
        (uint16_t)(dev_addr << 1),   // 7-bit -> 8-bit address
        (uint16_t)reg_addr,
        I2C_MEMADD_SIZE_8BIT,
        out,
        1,
        c->timeout_ms
    );

    return (st == HAL_OK);
}

static bool stm32_write_reg_u8(void *ctx, uint8_t dev_addr, uint8_t reg_addr, uint8_t value)
{
    i2c_stm32_ctx_t *c = (i2c_stm32_ctx_t*)ctx;
    if (!c || !c->hi2c) return false;

    HAL_StatusTypeDef st = HAL_I2C_Mem_Write(
        c->hi2c,
        (uint16_t)(dev_addr << 1),
        (uint16_t)reg_addr,
        I2C_MEMADD_SIZE_8BIT,
        &value,
        1,
        c->timeout_ms
    );

    return (st == HAL_OK);
}

i2c_if_t i2c_stm32_make(i2c_stm32_ctx_t *ctx)
{
    i2c_if_t i2c = {0};
    i2c.ctx = ctx;
    i2c.read_reg_u8  = stm32_read_reg_u8;
    i2c.write_reg_u8 = stm32_write_reg_u8;
    return i2c;
}
