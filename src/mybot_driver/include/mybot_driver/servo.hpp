#ifndef SERVO_H
#define SERVO_H

#include "ros2_pca9685/pca9685.h"
#define PCA9685_OSC 25000000
#define SERVO_FREQ 50
namespace mybot_driver{
    class Servo {
        private: 
            std::unique_ptr<Pca9685> pca9685_dev_;
            int channel_num;
            int min_us, max_us;
            float max_degree;
            float min_degree;
            float angle;
            double degreeToDutyCycle(float degree);
        public:
            Servo(int channel_num, int min_us = 500, int max_us = 2500, float min_degree=0., float max_degree = 180.);    
            ~Servo(){}
            void set_angle(float degree);
    };
}

#endif