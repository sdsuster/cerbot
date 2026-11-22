#pragma once

#include "shared_interfaces/msg/detected_arm.hpp"

namespace mybot_autonomy {

    struct Context{
        shared_interfaces::msg::DetectedArm detected_arms;
    };

}