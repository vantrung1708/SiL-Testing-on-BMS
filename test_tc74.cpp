#include <gtest/gtest.h>
#include "tc74.h"
#include "mock_i2c.hpp"

TEST(TC74, ReadTempOK)
{
    MockI2C mock;
    tc74_t dev{};
    i2c_if_t i2c = make_i2c_if(&mock);

    tc74_init(&dev, i2c, 0x48);

    // Giả lập cảm biến trả về 0x1E = 30°C
    EXPECT_CALL(mock, read_reg_u8(testing::_, 0x48, 0x00, testing::_))
        .WillOnce([](void*, uint8_t, uint8_t, uint8_t* out){
            *out = 0x1E;
            return true;
        });

    int8_t temp = 0;
    ASSERT_TRUE(tc74_read_temp_c(&dev, &temp));
    EXPECT_EQ(temp, 30);
}
