#pragma once

#include "mybot_autonomy/controller/base.hpp"
#include <moveit/move_group_interface/move_group_interface.hpp>

#include <memory>
#include <functional>
#include <string>

namespace  mybot_autonomy{
    class CameraController: public BaseController{
        private: 
            std::unique_ptr<moveit::planning_interface::MoveGroupInterface> move_group_;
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

            void print_info() {
                RCLCPP_INFO(
                    node_->get_logger(),
                    "CameraController is called"
                );
            }
    };
}