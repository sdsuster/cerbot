#include "mybot_driver/servo.hpp"
#include <algorithm>

namespace mybot_driver{
    double Servo::degreeToDutyCycle(float degree)
    {

        constexpr double MIN_PULSE_US = 1000.0;
        constexpr double MAX_PULSE_US = 2000.0;

        constexpr double PWM_PERIOD_US = 20000.0;
        

        const double angle = std::clamp(degree, min_degree, max_degree);

        const double pulse_us =
            MIN_PULSE_US +
            (angle / max_degree) * (max_us- min_us);

        return (pulse_us / PWM_PERIOD_US) * 100.0;
    }

    Servo::Servo(int channel_num, int min_us, int max_us, float min_degree, float max_degree):
        channel_num(channel_num), 
        pca9685_dev_{std::make_unique<Pca9685>()}, 
        min_us(min_us), 
        max_us(max_us), 
        min_degree(min_degree),
        max_degree(max_degree)
    {

        pca9685_dev_->Pca9685_SetPrescale(SERVO_FREQ, PCA9685_OSC);
        pca9685_dev_->Pca9685_PwrMode(Pca9685::PCA9685_MODE_NORMAL);
    }

    void Servo::set_angle(float degree){
        if (angle == degree )
            return;
        angle = degree;
        pca9685_dev_->Pca9685_LedPwmSet(channel_num, degreeToDutyCycle(degree));
    }
}