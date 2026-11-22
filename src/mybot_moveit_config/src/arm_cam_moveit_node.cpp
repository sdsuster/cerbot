#include "rclcpp/rclcpp.hpp"

class CameraArmMoveitNode: public rclcpp::Node{
    private:
    
    public:
    CameraArmMoveitNode(): rclcpp::Node("camera_arm_moveit_node"){

    }
    ~CameraArmMoveitNode(){}
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::NodeOptions node_options;


    rclcpp::Node::SharedPtr node = rclcpp::Node::make_shared("run_moveit_cpp", "", node_options);
    // RCLCPP_INFO(LOGGER, "Initialize[Camera Arm Moveit] node");

    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(node);
    std::thread([&executor]() { executor.spin(); }).detach();
}