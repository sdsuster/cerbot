#pragma once

#include "shared_interfaces/msg/detected_arm.hpp"

namespace mybot_autonomy {

    struct CameraConfig {
        const std::string ARM_TRACKER_TOPIC = "arm_tracker_topic";
        int image_width = 640;
        int image_height = 480;
        int center_x = image_width/2;
        int center_y = image_height/2;
        int focal_len = 4;
        std::vector<double> K ;
        std::vector<double> D ;


    
        double getfx() const {return K[0];}
        double getfy() const {return K[4];}
        double getcx() const { return K[2]; }
        double getcy() const { return K[5]; }

    };
    struct Context{
        shared_interfaces::msg::DetectedArm detected_arms;
        CameraConfig camera_config;
    };

}