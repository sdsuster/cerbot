#pragma once

#include "mybot_autonomy/controller/base.hpp"
#include <moveit/move_group_interface/move_group_interface.hpp>
#include <moveit_servo/servo.hpp>
#include <moveit_servo/utils/common.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include "mybot_autonomy/context.hpp"
#include <control_toolbox/pid.hpp>
#include <control_msgs/msg/joint_jog.hpp>

#include <moveit_msgs/srv/servo_command_type.hpp>
#include <memory>
#include <functional>
#include <string>

namespace  mybot_autonomy{
    class CameraController: public BaseController{
        private: 
            std::unique_ptr<moveit::planning_interface::MoveGroupInterface> move_group_;
            std::shared_ptr<rclcpp::Publisher<control_msgs::msg::JointJog>> joint_pub_;
            std::shared_ptr<rclcpp::Client<moveit_msgs::srv::ServoCommandType>> switch_client_;
            moveit_servo::CommandType command_type = moveit_servo::CommandType::JOINT_JOG;
            control_toolbox::Pid pan_pid_;
            control_toolbox::Pid tilt_pid_;
            rclcpp::Time last_update_time_;

        public:
            enum class MoveStatus
            {
                Accepted,
                Feedback,
                Succeeded,
                Failed,
                Rejected
            };

            using StatusCallback = std::function<void(MoveStatus, const std::string&)>;

            explicit CameraController(rclcpp::Node::SharedPtr node);
            ~CameraController() override{}

            bool move_to(double pan_degrees, double tilt_degrees);
            bool move_to_async(
                double pan_degrees,
                double tilt_degrees,
                StatusCallback status_callback);

            void joint_pan(float vel);
            void joint_tilt(float vel);
            void publishJointJog( 
        const std::vector<std::string> &joint_names,
        const std::vector<double> &velocities);

            void trackTarget(double error_x, double error_y);

            void print_info() {
                RCLCPP_INFO(
                    node_->get_logger(),
                    "CameraController is called"
                );
            }
            void stopTracking();
    };
    
    
}