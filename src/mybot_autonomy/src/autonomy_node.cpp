#include "mybot_autonomy/autonomy_node.hpp"

#include <chrono>

using namespace std::chrono_literals;

namespace mybot_autonomy {

AutonomyNode::AutonomyNode()
    : Node("autonomy_node")
{
    init_parameters();

    behavior_manager_ = std::make_unique<BehaviorManager>();

    // Callback group for hand detection
    hand_callback_group_ = this->create_callback_group(
        rclcpp::CallbackGroupType::MutuallyExclusive
    );

    rclcpp::SubscriptionOptions sub_options;
    sub_options.callback_group = hand_callback_group_;

    hand_sub_ = this->create_subscription<
        shared_interfaces::msg::DetectedArm>(
        "detected_arm",
        rclcpp::SensorDataQoS(),
        std::bind(
            &AutonomyNode::detected_arm_callback,
            this,  // Correct: bind the node instance
            std::placeholders::_1
        ),
        sub_options
    );

    // Callback group for autonomy timer
    timer_callback_group_ = this->create_callback_group(
        rclcpp::CallbackGroupType::MutuallyExclusive
    );

    update_timer_ = this->create_wall_timer(
        50ms,
        std::bind(
            &AutonomyNode::updateAutonomy,
            this  // Correct: bind the node instance
        ),
        timer_callback_group_
    );

    RCLCPP_INFO(
        this->get_logger(),
        "Autonomy node started"
    );
}
void AutonomyNode::detected_arm_callback(shared_interfaces::msg::DetectedArm::SharedPtr msg){
    this->context_.detected_arms = *msg;
    // RCLCPP_INFO(this->get_logger(), "Received MSG");
}
void AutonomyNode::init_parameters()
{
    this->declare_parameter(this->ARM_TRACKER_TOPIC, "detected_arms");
    this->declare_parameter("camera.image_width", 640);
    this->declare_parameter("camera.image_height", 480);
    this->declare_parameter<std::vector<double>>(
        "camera.K",
        {
            822.317, 0.0, 319.495,
            0.0, 822.317, 242.502,
            0.0, 0.0, 1.0
        }
    );

    this->declare_parameter<std::vector<double>>("camera.D", {-0.0449369, 1.17277,0, 0, -3.63244});

    this->context_.camera_config.image_width = this->get_parameter("camera.image_width").as_int();
    this->context_.camera_config.image_height = this->get_parameter("camera.image_height").as_int();

    this->context_.camera_config.K = this->get_parameter("camera.K").as_double_array();
    this->context_.camera_config.D = this->get_parameter("camera.D").as_double_array();
    
}

void AutonomyNode::initialize_controllers()
{

    RCLCPP_INFO(get_logger(), "Initializing Controllers...");
    camera_controller_ = std::make_unique<CameraController>(shared_from_this());
}

void AutonomyNode::initialize_behaviors()
{
    RCLCPP_INFO(get_logger(), "Initializing Behaviors...");
    behavior_manager_->registerBehavior(
        constant::IDLE,
        std::make_unique<IdleBehaviour>(*camera_controller_));
    behavior_manager_->registerBehavior(
        constant::ARM_TRACKING,
        std::make_unique<ArmTrackingBehavior>(*camera_controller_, context_.camera_config));
}

// void AutonomyNode::hand_callback(
//     const shared_interfaces::msg::DetectedArm::SharedPtr msg)
// {
//     // context_.detected_arms.detected = msg->target_valid;
//     // context_.detected_arms.pan_angle = msg->pan_angle;
//     // context_.detected_arms.tilt_angle = msg->tilt_angle;
//     // context_.detected_arms.confidence = msg->confidence;
// }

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
    behavior_manager_->switchBehavior(constant::ARM_TRACKING);
    behavior_manager_->update(context_);

    // RCLCPP_INFO(get_logger(), "HEIII");
}
}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<mybot_autonomy::AutonomyNode>();

    node->initialize_controllers();
    node->initialize_behaviors();

    RCLCPP_INFO(node->get_logger(), "Init Thread");
    rclcpp::executors::MultiThreadedExecutor executor(
        rclcpp::ExecutorOptions(),
        2
    );
    executor.add_node(node);
    executor.spin();

    rclcpp::shutdown();
    return 0;
}