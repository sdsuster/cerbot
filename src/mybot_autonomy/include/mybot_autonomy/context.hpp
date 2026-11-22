#pragma once

#include "shared_interfaces/msg/arm_detect.hpp"

namespace mybot_autonomy {

    struct Context{
        shared_interfaces::msg::ArmDetect detected_arms;
    };

}