#pragma once
#include <gmock/gmock.h>
#include "i2c_if.h"

class MockI2C
{
public:
    MOCK_METHOD(bool, read_reg_u8, (void* ctx, uint8_t dev, uint8_t reg, uint8_t* out));
    MOCK_METHOD(bool, write_reg_u8, (void* ctx, uint8_t dev, uint8_t reg, uint8_t val));
};

// Helper: chuyển MockI2C thành i2c_if_t (function pointer)
static inline bool thunk_read(void* ctx, uint8_t dev, uint8_t reg, uint8_t* out)
{
    return reinterpret_cast<MockI2C*>(ctx)->read_reg_u8(ctx, dev, reg, out);
}
static inline bool thunk_write(void* ctx, uint8_t dev, uint8_t reg, uint8_t val)
{
    return reinterpret_cast<MockI2C*>(ctx)->write_reg_u8(ctx, dev, reg, val);
}

static inline i2c_if_t make_i2c_if(MockI2C* mock)
{
    i2c_if_t i2c{};
    i2c.ctx = mock;
    i2c.read_reg_u8 = thunk_read;
    i2c.write_reg_u8 = thunk_write;
    return i2c;
}
