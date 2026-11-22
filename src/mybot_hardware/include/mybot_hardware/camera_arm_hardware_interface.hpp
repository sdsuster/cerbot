#ifndef MYBOT_ARM_CAMERA_HARDWARE_H
#define MYBOT_ARM_CAMERA_HARDWARE_H


#include "hardware_interface/system_interface.hpp"
#include <string>
#include <vector>
#include "ros2_pca9685/servo.hpp"

namespace mybot_hardware{

    class CameraArmHardware: public hardware_interface::SystemInterface{
    public:
        CameraArmHardware();

        hardware_interface::CallbackReturn on_init(
            const hardware_interface::HardwareComponentInterfaceParams & params) override;
        hardware_interface::CallbackReturn on_configure(
            const rclcpp_lifecycle::State & previous_state) override;
        hardware_interface::CallbackReturn on_activate(
            const rclcpp_lifecycle::State & previous_state) override;

        hardware_interface::CallbackReturn on_deactivate(
            const rclcpp_lifecycle::State & previous_state) override;

        hardware_interface::return_type read(
            const rclcpp::Time & time,
            const rclcpp::Duration & period) override;

        hardware_interface::return_type write(
            const rclcpp::Time & time,
            const rclcpp::Duration & period) override;
    private:
        // std::vector<JoinData> joints;
        std::unique_ptr<ros2_pca9685::Servo> panServo;
        std::unique_ptr<ros2_pca9685::Servo> tiltServo;
    };

}
    

#endif