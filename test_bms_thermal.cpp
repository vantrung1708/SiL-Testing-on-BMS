#include <gtest/gtest.h>
#include "bms_thermal.h"

TEST(BmsThermal, ProfileTriggersShutdown)
{
    bms_th_config_t cfg{};
    cfg.warn_limit_c = 60;
    cfg.derate_limit_c = 70;
    cfg.shutdown_limit_c = 90;
    cfg.hysteresis_c = 5;
    cfg.ema_alpha = 0.4f;

    bms_th_status_t st{};
    bms_th_init(&st, 25);

    float profile[] = {25,30,35,45,55,65,75,85,
                   95,95,95,95,95,95,95,95};

    for (float t : profile)
    {
        bms_th_update(&st, &cfg, t, true);
    }

    EXPECT_EQ(st.state, BMS_TH_SHUTDOWN);
    EXPECT_FALSE(st.sensor_fault);
}
