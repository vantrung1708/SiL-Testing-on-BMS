
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BMS_THERMAL_H
#define BMS_THERMAL_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    BMS_TH_NORMAL = 0,
    BMS_TH_WARN,
    BMS_TH_DERATE,
    BMS_TH_SHUTDOWN,
} bms_th_state_t;

typedef struct
{
    float temp_filtered_c;
    bms_th_state_t state;
    bool sensor_fault;
} bms_th_status_t;

typedef struct
{
    float warn_limit_c;
    float derate_limit_c;
    float shutdown_limit_c;
    float hysteresis_c;
    float ema_alpha;

    // tuỳ chọn: yêu cầu vượt shutdown trong N mẫu liên tiếp
    uint32_t shutdown_qualify_count;
} bms_th_config_t;

void bms_th_init(bms_th_status_t *st, float initial_temp_c);
void bms_th_update(bms_th_status_t *st,
                   const bms_th_config_t *cfg,
                   float new_temp_c,
                   bool temp_valid);

#endif // BMS_THERMAL_H

#ifdef __cplusplus
}
#endif
