#ifndef TC74_H
#define TC74_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "i2c_if.h"

typedef struct
{
    i2c_if_t i2c;
    uint8_t  dev_addr;   // địa chỉ I2C 7-bit (đã shift tuỳ quy ước)
} tc74_t;

// Khởi tạo driver
void tc74_init(tc74_t *dev, i2c_if_t i2c, uint8_t dev_addr);

// Đọc nhiệt độ (độ C) từ cảm biến. Trả về true nếu đọc thành công.
bool tc74_read_temp_c(const tc74_t *dev, int8_t *out_temp_c);

#ifdef __cplusplus
}
#endif

#endif // TC74_H
