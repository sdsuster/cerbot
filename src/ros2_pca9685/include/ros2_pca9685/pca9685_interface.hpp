#pragma once

#include <cstdint>
#include "ros2_pca9685/pca9685_hal.h"

class IPca9685
{
public:

    typedef enum{
        PCA9685_MODE_NORMAL = 0x00,
        PCA9685_MODE_SLEEP  = 0x01,
    } Pca9685_PwrMode_t;
    
    virtual ~IPca9685() = default;

    virtual Pca9685Hal::Pca9685_Error_t Pca9685_LedPwmSet(
        const std::uint8_t led_no,
        const double d_cycle,
        const double delay = 0.0
    ) = 0;

    virtual Pca9685Hal::Pca9685_Error_t Pca9685_SetPrescale(
        const double frequency,
        const double osc_clk_hz
    ) = 0;

    virtual Pca9685Hal::Pca9685_Error_t Pca9685_PwrMode(
        const Pca9685_PwrMode_t pwr_mode
    ) = 0;
};