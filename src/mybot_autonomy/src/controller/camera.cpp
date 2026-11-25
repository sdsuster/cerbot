#include "mybot_autonomy/controller/camera.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
#include <utility>

using namespace moveit_servo;
namespace mybot_autonomy {

    CameraController::CameraController(rclcpp::Node::SharedPtr node)
    : BaseController(std::move(node))
    {

        RCLCPP_INFO(node_->get_logger(), "Initializing Camera Controller..");
        RCLCPP_INFO(node_->get_logger(), "Initializing Move Group Interface..");
        move_group_ = std::make_unique<moveit::planning_interface::MoveGroupInterface>(node_, "camera_arm");
        move_group_->setMaxVelocityScalingFactor(0.4);
        move_group_->setMaxAccelerationScalingFactor(0.4);



        joint_pub_ =
            node_->create_publisher<control_msgs::msg::JointJog>(
                "/servo_node/delta_joint_cmds", 10);
        switch_client_ =
            node_->create_client<moveit_msgs::srv::ServoCommandType>(
                "/servo_node/switch_command_type");

        pan_pid_.initialize(
            0.001,  // Kp
            0.0,    // Ki
            0.0,    // Kd
            0.5,    // Maximum velocity
            -0.5,     // Minimum velocity

    control_toolbox::AntiWindupStrategy::NONE
        );
        tilt_pid_.initialize(
            0.001,  // Kp
            0.0,    // Ki
            0.0,    // Kd
            0.5,    // Maximum velocity
            -0.5,     // Minimum velocity

             control_toolbox::AntiWindupStrategy::NONE
        );

        last_update_time_ = rclcpp::Clock().now();
        

        auto request =
            std::make_shared<
                moveit_msgs::srv::ServoCommandType::Request>();

        // if (!switch_client_->wait_for_service(
        //     std::chrono::seconds(5)))
        // {
        //     RCLCPP_ERROR(
        //         node_->get_logger(),
        //         "Servo switch service unavailable");
        //     exit(1);
        // }

        request->command_type =
            moveit_msgs::srv::ServoCommandType::Request::JOINT_JOG;
        switch_client_->async_send_request(request);

        RCLCPP_INFO(node_->get_logger(), "Init Camera Controller Done");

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

    // void CameraController::move_camera_angle(const CameraConfig& cam_config, shared_interfaces::msg::DetectedArm arm, StatusCallback status_callback) const
    // {
    //     const double error_x = u - cam_config.getcx();
    //     const double error_y = cam_config.getcy() - v;

    //     const double yaw_error = std::atan2(error_x, cam_config.getfx());
    //     const double pitch_error = std::atan2(error_y, cam_config.getfy());

    //     return {yaw_error, pitch_error};
    // }

    void CameraController::trackTarget(double error_x, double error_y)
    {    
        const auto now = rclcpp::Clock().now();
        const double dt = (now - last_update_time_).seconds();
        last_update_time_ = now;

        // Protect against invalid timing
        if (dt <= 0.0 || dt > 0.2) {
            pan_pid_.reset();
            tilt_pid_.reset();
            return;
        }

        // Image-space errors
        // const double error_x = target_x - image_center_x_;
        // const double error_y = target_y - image_center_y_;

        // Deadband to reduce jitter
        if (std::abs(error_x) < 5 &&
            std::abs(error_y) < 5)
        {
            stopTracking();
            return;
        }

        // PID outputs: joint velocity in rad/s
        double pan_velocity =
            pan_pid_.compute_command(error_x, dt);

        double tilt_velocity =
            tilt_pid_.compute_command(error_y, dt);
        
        RCLCPP_INFO(node_->get_logger(), "Vel: %f, %f", pan_velocity, tilt_velocity);
        publishJointJog({"servo_1_link_joint", "camera_bracket_link_joint"}, {pan_velocity, tilt_velocity});
    }
    void CameraController::stopTracking(){
        pan_pid_.reset();
        tilt_pid_.reset();

        publishJointJog({"servo_1_link_joint", "camera_bracket_link_joint"}, {0.0, 0.0});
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

    void CameraController::publishJointJog(
        const std::vector<std::string> &joint_names,
        const std::vector<double> &velocities)
    {
        control_msgs::msg::JointJog msg;

        msg.header.stamp = node_->now();
        msg.joint_names = joint_names;
        msg.velocities =  velocities;

        joint_pub_->publish(msg);
    }

    void CameraController::joint_pan(float vel){
        // publishJointJog("servo_1_link_joint", vel);
    }

    void CameraController::joint_tilt(float vel){
        // publishJointJog("camera_bracket_link_joint", vel);
    }

}