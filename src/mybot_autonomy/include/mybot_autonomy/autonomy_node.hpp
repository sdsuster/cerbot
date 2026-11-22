#pragma once

#include "rclcpp/rclcpp.hpp"
#include "mybot_autonomy/context.hpp"
#include "mybot_autonomy/behavior/manager.hpp"
#include "mybot_autonomy/controller/camera.hpp"

namespace mybot_autonomy {
    namespace constant {
        const std::string IDLE = "IDLE";
    }
    class AutonomyNode : public rclcpp::Node
    {
    public:
        AutonomyNode();
        void initialize_controllers();
        void initialize_behaviors();

    private:
        // ROS 2 callbacks
        void handCallback(
            const shared_interfaces::msg::DetectedArm::SharedPtr msg);

        void updateAutonomy();

        // Robot state
        Context context_;

        // Behavior manager
        std::unique_ptr<BehaviorManager> behavior_manager_;

        // ROS 2 subscriber
        rclcpp::Subscription<
            shared_interfaces::msg::DetectedArm
        >::SharedPtr hand_sub_;

        // Autonomy update timer
        rclcpp::TimerBase::SharedPtr update_timer_;
        std::unique_ptr<CameraController> camera_controller_;
    };
}