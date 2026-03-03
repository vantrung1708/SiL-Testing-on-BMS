#ifndef I2C_IF_H
#define I2C_IF_H

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    // Con trỏ ngữ cảnh cho từng platform (HAL handle, v.v.)
    void *ctx;

    // Hàm đọc 1 byte từ một địa chỉ thanh ghi (register) của thiết bị I2C
    bool (*read_reg_u8)(void *ctx, uint8_t dev_addr, uint8_t reg_addr, uint8_t *out);

    // Hàm ghi 1 byte vào một địa chỉ thanh ghi của thiết bị I2C
    bool (*write_reg_u8)(void *ctx, uint8_t dev_addr, uint8_t reg_addr, uint8_t value);
} i2c_if_t;

#endif // I2C_IF_H
