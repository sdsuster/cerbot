#pragma once

#include "rclcpp/rclcpp.hpp"
#include "mybot_autonomy/context.hpp"
#include "mybot_autonomy/behavior/manager.hpp"
#include "mybot_autonomy/controller/camera.hpp"
#include "mybot_autonomy/behavior/idle.hpp"
#include "mybot_autonomy/behavior/arm_tracking.hpp"

namespace mybot_autonomy {
    namespace constant {
        const std::string IDLE = "IDLE";
        const std::string ARM_TRACKING = "ARM_TRACKING";
    }

    class AutonomyNode : public rclcpp::Node
    {
    public:
        AutonomyNode();
        void initialize_controllers();
        void initialize_behaviors();
        inline static const std::string ARM_TRACKER_TOPIC = "arm_tracker_topic";
        std::shared_ptr<rclcpp::Subscription<shared_interfaces::msg::DetectedArm>> arm_detected_subscriber_;
        std::shared_ptr<rclcpp::CallbackGroup > hand_callback_group_;
        std::shared_ptr<rclcpp::CallbackGroup > timer_callback_group_;


        void detected_arm_callback(const shared_interfaces::msg::DetectedArm::SharedPtr msg);
    // void topic_callback(const std_msgs::msg::String::SharedPtr msg) const
    // {
    //   RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
    // }

    private:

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


        void init_parameters();
    };
}