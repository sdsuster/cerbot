// #include "mybot_driver/servo.hpp"
// #include <rclcpp/rclcpp.hpp>


// class ServoTest : public rclcpp::Node
// {
// public:
//     ServoTest() : Node("servo_test")
//     {
//         // Initialize your servo driver here

//         mybot_driver::Servo servo_driver(15);
//         servo_driver.set_angle(90); // Set the servo to 90 degrees

//         RCLCPP_INFO(this->get_logger(), "Servo test started");
//     }
// };
// int main(int argc, char **argv)
// {
//     rclcpp::init(argc, argv);
//     rclcpp::spin(std::make_shared<ServoTest>());
//     rclcpp::shutdown();
//     return 0;
// }