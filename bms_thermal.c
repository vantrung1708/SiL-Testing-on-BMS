#include "bms_thermal.h"

/*
 * Thuật toán bảo vệ nhiệt (demo):
 * - Dùng EMA để lọc tín hiệu.
 * - FSM gồm NORMAL, WARN, DERATE, SHUTDOWN.
 * - Áp dụng hysteresis khi quay lại trạng thái thấp hơn.
 * - Khi mất tín hiệu cảm biến (temp_valid=false), đặt sensor_fault và chuyển sang DERATE (chính sách demo).
 */

static float ema(float old_val, float new_val, float alpha)
{
    return alpha * new_val + (1.0f - alpha) * old_val;
}

void bms_th_init(bms_th_status_t *st, float initial_temp_c)
{
    if (!st) return;
    st->temp_filtered_c = initial_temp_c;
    st->state = BMS_TH_NORMAL;
    st->sensor_fault = false;
}

void bms_th_update(bms_th_status_t *st,
                   const bms_th_config_t *cfg,
                   float new_temp_c,
                   bool temp_valid)
{
    if (!st || !cfg) return;

    if (!temp_valid)
    {
        st->sensor_fault = true;

        // Chính sách an toàn (demo):
        // - Trong dự án thực tế, trạng thái an toàn phụ thuộc ASIL, phân tích hazard và yêu cầu.
        // - Ở đây chọn DERATE để vẫn cho xe hoạt động ở mức hạn chế.
        if (st->state < BMS_TH_DERATE) st->state = BMS_TH_DERATE;
        return;
    }

    st->sensor_fault = false;

    // Lọc EMA
    st->temp_filtered_c = ema(st->temp_filtered_c, new_temp_c, cfg->ema_alpha);

    float T = st->temp_filtered_c;
    float H = cfg->hysteresis_c;

    switch (st->state)
    {
    case BMS_TH_NORMAL:
        if (T >= cfg->warn_limit_c)
            st->state = BMS_TH_WARN;
        break;

    case BMS_TH_WARN:
        if (T >= cfg->derate_limit_c)
            st->state = BMS_TH_DERATE;
        else if (T <= cfg->warn_limit_c - H)
            st->state = BMS_TH_NORMAL;
        break;

    case BMS_TH_DERATE:
        if (T >= cfg->shutdown_limit_c)
            st->state = BMS_TH_SHUTDOWN;
        else if (T <= cfg->derate_limit_c - H)
            st->state = BMS_TH_WARN;
        break;

    case BMS_TH_SHUTDOWN:
        // Chỉ cho phép quay lại khi nhiệt giảm đủ sâu
        if (T <= cfg->shutdown_limit_c - H)
            st->state = BMS_TH_DERATE;
        break;

    default:
        st->state = BMS_TH_NORMAL;
        break;
    }
}
