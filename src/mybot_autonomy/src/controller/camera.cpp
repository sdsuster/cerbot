#include "mybot_autonomy/controller/camera.hpp"

#include <algorithm>
#include <cmath>
#include <vector>
#include <utility>

namespace mybot_autonomy {

    CameraController::CameraController(rclcpp::Node::SharedPtr node)
    : BaseController(std::move(node))
    {
        move_group_ = std::make_unique<moveit::planning_interface::MoveGroupInterface>(node_, "camera_arm");
        move_group_->setMaxVelocityScalingFactor(0.4);
        move_group_->setMaxAccelerationScalingFactor(0.4);
        

        // const auto robot_model = move_group_->getRobotModel();
        // const auto* joint_group = robot_model->getJointModelGroup("camera_arm");
        // if (joint_group)
        // {
        //     for (const auto& variable_name : joint_group->getVariableNames())
        //     {
        //         const auto& bounds = robot_model->getVariableBounds(variable_name);
        //         if (!bounds.velocity_bounded_)
        //         {
        //             RCLCPP_INFO(
        //                 node_->get_logger(),
        //                 "Joint '%s' has no configured velocity limit",
        //                 variable_name.c_str()
        //             );
        //             continue;
        //         }

        //         RCLCPP_INFO(
        //             node_->get_logger(),
        //             "Joint '%s' velocity limit: %.3f rad/s (effective with scaling: %.3f rad/s)",
        //             variable_name.c_str(),
        //             bounds.max_velocity_,
        //             bounds.max_velocity_ * velocity_scaling
        //         );
        //     }
        // }
    }

    bool CameraController::move_to(double pan_degrees, double tilt_degrees)
    {
        constexpr double deg_to_rad =
            3.14159265358979323846 / 180.0;
        constexpr double pan_min_degrees = -90.0;
        constexpr double pan_max_degrees = 90.0;
        constexpr double tilt_min_degrees = 0.0;
        constexpr double tilt_max_degrees = 180.0;

        pan_degrees = std::clamp(pan_degrees, pan_min_degrees, pan_max_degrees);
        tilt_degrees = std::clamp(tilt_degrees, tilt_min_degrees, tilt_max_degrees);

        std::vector<double> joint_values = {
            pan_degrees * deg_to_rad,
            tilt_degrees * deg_to_rad
        };

        move_group_->setJointValueTarget(joint_values);

        moveit::planning_interface::MoveGroupInterface::Plan plan;
        const moveit::core::MoveItErrorCode planning_result = move_group_->plan(plan);
        if (!planning_result)
        {
            RCLCPP_WARN(
                node_->get_logger(),
                "Failed to plan camera move to pan %.1f deg and tilt %.1f deg",
                pan_degrees,
                tilt_degrees
            );
            return false;
        }

        const moveit::core::MoveItErrorCode execution_result = move_group_->execute(plan);
        if (!execution_result)
        {
            RCLCPP_WARN(
                node_->get_logger(),
                "Failed to execute camera move to pan %.1f deg and tilt %.1f deg",
                pan_degrees,
                tilt_degrees
            );
            return false;
        }

        RCLCPP_INFO(
            node_->get_logger(),
            "Moving camera to pan %.1f deg and tilt %.1f deg",
            pan_degrees,
            tilt_degrees
        );
        return true;
    }

    bool CameraController::move_to_async(
        double pan_degrees,
        double tilt_degrees,
        StatusCallback status_callback)
    {
        constexpr double deg_to_rad =
            3.14159265358979323846 / 180.0;
        constexpr double pan_min_degrees = -90.0;
        constexpr double pan_max_degrees = 90.0;
        constexpr double tilt_min_degrees = 0.0;
        constexpr double tilt_max_degrees = 180.0;

        pan_degrees = std::clamp(pan_degrees, pan_min_degrees, pan_max_degrees);
        tilt_degrees = std::clamp(tilt_degrees, tilt_min_degrees, tilt_max_degrees);

        auto report = [status_callback = std::move(status_callback)](
            MoveStatus status,
            const std::string& detail) {
            if (status_callback)
            {
                status_callback(status, detail);
            }
        };

        auto& move_group_client = move_group_->getMoveGroupClient();
        if (!move_group_client.action_server_is_ready())
        {
            report(MoveStatus::Failed, "MoveGroup action server is unavailable");
            return false;
        }

        const std::vector<double> joint_values = {
            pan_degrees * deg_to_rad,
            tilt_degrees * deg_to_rad
        };

        if (!move_group_->setJointValueTarget(joint_values))
        {
            report(MoveStatus::Failed, "Camera joint target is outside the configured limits");
            return false;
        }

        auto goal = moveit_msgs::action::MoveGroup::Goal();
        move_group_->constructMotionPlanRequest(goal.request);
        goal.planning_options.plan_only = false;

        using ActionClient = rclcpp_action::Client<moveit_msgs::action::MoveGroup>;
        using GoalHandle = ActionClient::GoalHandle;
        auto goal_options = ActionClient::SendGoalOptions();
        goal_options.goal_response_callback =
            [report](GoalHandle::SharedPtr goal_handle) {
                if (goal_handle)
                {
                    report(MoveStatus::Accepted, "Camera motion goal accepted");
                }
                else
                {
                    report(MoveStatus::Rejected, "Camera motion goal rejected");
                }
            };
        goal_options.feedback_callback =
            [report](
                GoalHandle::SharedPtr,
                const std::shared_ptr<const moveit_msgs::action::MoveGroup::Feedback> feedback) {
                report(MoveStatus::Feedback, feedback->state);
            };
        goal_options.result_callback =
            [report](const GoalHandle::WrappedResult& result) {
                if (result.code == rclcpp_action::ResultCode::SUCCEEDED &&
                    result.result &&
                    result.result->error_code.val == moveit_msgs::msg::MoveItErrorCodes::SUCCESS)
                {
                    report(MoveStatus::Succeeded, "Camera motion completed");
                }
                else
                {
                    report(MoveStatus::Failed, "Camera motion failed");
                }
            };

        move_group_client.async_send_goal(goal, goal_options);
        report(
            MoveStatus::Feedback,
            "Submitted camera target: pan " + std::to_string(pan_degrees) +
                " deg, tilt " + std::to_string(tilt_degrees) + " deg"
        );
        return true;
    }

}