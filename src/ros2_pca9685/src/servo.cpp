#include "ros2_pca9685/servo.hpp"
#include <algorithm>

namespace ros2_pca9685{

    double Servo::degreeToDutyCycle(float degree)
    {

        

        const double angle = std::clamp(degree, limit_bot, limit_top);

        const float servo_angle = angle + config.angle_offset;
        double pulse_us = 0.0;

        if(config.inverse) {
            pulse_us =
                config.max_us -
                (servo_angle / config.max_angle) * (config.max_us - config.min_us);
        } else {
            pulse_us =
                config.min_us +
                (servo_angle / config.max_angle) * (config.max_us - config.min_us);

        }

        return (pulse_us / config.PWM_PERIOD_US) * 100.0;
    }

    Servo::Servo(IPca9685& pca9685, const ServoConfig& config):
        pca9685_dev_(pca9685),
        config(config)
    {
        limit_bot = config.min_angle + config.offset_min;
        limit_top = config.max_angle  + config.offset_max;

    }

    void Servo::set_angle(float degree){
        if (angle == degree)
            return;
        angle = degree;
        pca9685_dev_.Pca9685_LedPwmSet(config.channel, degreeToDutyCycle(degree));
    }
}