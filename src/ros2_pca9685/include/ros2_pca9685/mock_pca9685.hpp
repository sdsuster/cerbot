#pragma once

#include <gmock/gmock.h>
#include "ros2_pca9685/pca9685_interface.hpp"

class MockPca9685 : public IPca9685
{
public:
    MOCK_METHOD(
        Pca9685Hal::Pca9685_Error_t,
        Pca9685_LedPwmSet,
        (const std::uint8_t, const double, const double),
        (override)
    );

    MOCK_METHOD(
        Pca9685Hal::Pca9685_Error_t,
        Pca9685_SetPrescale,
        (const double, const double),
        (override)
    );

    MOCK_METHOD(
        Pca9685Hal::Pca9685_Error_t,
        Pca9685_PwrMode,
        (const Pca9685_PwrMode_t),
        (override)
    );
};