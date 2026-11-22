#ifndef SERVO_H
#define SERVO_H

#include "ros2_pca9685/pca9685_interface.hpp"
#include "ros2_pca9685/pca9685.h"
#define PCA9685_OSC 25000000
#define SERVO_FREQ 50
namespace ros2_pca9685{

    struct ServoConfig {
        int channel = 0;
        float min_angle = 0;
        float angle_offset = 0;
        float max_angle = 180;
        float offset_min = 0;
        float offset_max = 0;
        float min_us = 500.f;
        float max_us = 2500.f;
        bool inversed = false;
        float PWM_PERIOD_US = 20000.0f;
    };
    class Servo {
        private: 
            IPca9685 &pca9685_dev_;
            ServoConfig config;
            float angle = 0.0;
            float limit_bot;
            float limit_top;
            
            
            double degreeToDutyCycle(float degree);
        public:
            explicit Servo(IPca9685& pca9685_dev_, const ServoConfig& config);    
            ~Servo(){}
            void set_angle(float degree);
    };
}

#endif