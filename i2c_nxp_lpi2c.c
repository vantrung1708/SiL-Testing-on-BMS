#include "i2c_if.h"
#include "fsl_lpi2c.h"   // header trong MCUXpresso SDK

typedef struct
{
    LPI2C_Type *base;
    lpi2c_master_handle_t handle;
    uint32_t src_clock_hz;
} i2c_nxp_ctx_t;

static bool nxp_read_reg_u8(void *ctx, uint8_t dev_addr, uint8_t reg_addr, uint8_t *out)
{
    i2c_nxp_ctx_t *c = (i2c_nxp_ctx_t*)ctx;
    if (!c || !out) return false;

    lpi2c_master_transfer_t xfer = {0};
    xfer.slaveAddress = dev_addr;
    xfer.direction = kLPI2C_Read;
    xfer.subaddress = reg_addr;
    xfer.subaddressSize = 1;
    xfer.data = out;
    xfer.dataSize = 1;
    xfer.flags = kLPI2C_TransferDefaultFlag;

    status_t st = LPI2C_MasterTransferBlocking(c->base, &xfer);
    return (st == kStatus_Success);
}

static bool nxp_write_reg_u8(void *ctx, uint8_t dev_addr, uint8_t reg_addr, uint8_t value)
{
    i2c_nxp_ctx_t *c = (i2c_nxp_ctx_t*)ctx;
    if (!c) return false;

    uint8_t data = value;

    lpi2c_master_transfer_t xfer = {0};
    xfer.slaveAddress = dev_addr;
    xfer.direction = kLPI2C_Write;
    xfer.subaddress = reg_addr;
    xfer.subaddressSize = 1;
    xfer.data = &data;
    xfer.dataSize = 1;
    xfer.flags = kLPI2C_TransferDefaultFlag;

    status_t st = LPI2C_MasterTransferBlocking(c->base, &xfer);
    return (st == kStatus_Success);
}

i2c_if_t i2c_nxp_make(i2c_nxp_ctx_t *ctx)
{
    i2c_if_t i2c = {0};
    i2c.ctx = ctx;
    i2c.read_reg_u8  = nxp_read_reg_u8;
    i2c.write_reg_u8 = nxp_write_reg_u8;
    return i2c;
}
