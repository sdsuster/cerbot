#include "mybot_autonomy/autonomy_node.hpp"
#include "mybot_autonomy/behavior/idle.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace mybot_autonomy {

AutonomyNode::AutonomyNode()
    : Node("autonomy_node")
{
    // Initialize behavior manager
    behavior_manager_ = std::make_unique<BehaviorManager>();

    // Subscribe to hand tracking
    // hand_sub_ = this->create_subscription<
    //     shared_interfaces::msg::ArmDetect>(
    //     "/hand_tracking/target",
    //     10,
    //     std::bind(
    //         &AutonomyNode::handCallback,
    //         this,
    //         std::placeholders::_1
    //     )
    // );

    // Update autonomy at 20 Hz
    update_timer_ = this->create_wall_timer(
        50ms,
        std::bind(
            &AutonomyNode::updateAutonomy,
            this
        )
    );

    RCLCPP_INFO(
        this->get_logger(),
        "Autonomy node started"
    );
}

void AutonomyNode::initialize_controllers()
{
    camera_controller_ = std::make_unique<CameraController>(shared_from_this());
}

void AutonomyNode::initialize_behaviors()
{
    behavior_manager_->registerBehavior(
        constant::IDLE,
        std::make_unique<IdleBehaviour>(*camera_controller_));
}

void AutonomyNode::handCallback(
    const shared_interfaces::msg::DetectedArm::SharedPtr msg)
{
    // context_.detected_arms.detected = msg->target_valid;
    // context_.detected_arms.pan_angle = msg->pan_angle;
    // context_.detected_arms.tilt_angle = msg->tilt_angle;
    // context_.detected_arms.confidence = msg->confidence;
}

void AutonomyNode::updateAutonomy()
{
    // Select behavior
    // if (context_.safety.emergency_stop)
    // {
    //     behavior_manager_->switchBehavior(BehaviorType::STOP);
    // }
    // else if (context_.hand.detected)
    // {
    //     behavior_manager_->switchBehavior(BehaviorType::FOLLOW_HAND);
    // }
    // else
    // {
    //     behavior_manager_->switchBehavior(BehaviorType::IDLE);
    // }

    // Execute current behavior
    behavior_manager_->switchBehavior(constant::IDLE);
    behavior_manager_->update(context_);
}
}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<mybot_autonomy::AutonomyNode>();

    node->initialize_controllers();
    node->initialize_behaviors();

    rclcpp::spin(node);

    rclcpp::shutdown();
    return 0;
}