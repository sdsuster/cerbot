#include "ros2_pca9685/pca9685_hardware_interface.hpp"
#include "ros2_pca9685/mock_pca9685.hpp"
#include "ros2_pca9685/pca9685.h"
#include "ros2_pca9685/servo.hpp"
#include <cmath>

#include "pluginlib/class_list_macros.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"

namespace ros2_pca9685
{

hardware_interface::CallbackReturn
PCA9685Hardware::on_init(const hardware_interface::HardwareComponentInterfaceParams & info)
{
    if (SystemInterface::on_init(info) !=
        hardware_interface::CallbackReturn::SUCCESS)
    {
        return hardware_interface::CallbackReturn::ERROR;
    }

    size_t num_joints = info_.joints.size();

    hw_commands_.resize(num_joints, 0.0);
    hw_states_.resize(num_joints, 0.0);

    servo_freq_ = 50;
    pca9685_osc_ = 25000000;
    // min_offset_ms_ = 0.5;
    // max_offset_ms_ = 2.5;
    bool use_mock = (info_.hardware_parameters["use_mock_hardware"] == "true");

    if(use_mock) {

        pca9685_dev_ = std::make_unique<testing::NiceMock<MockPca9685>>();

    }else {

        pca9685_dev_ = std::make_unique<Pca9685>(
            "/dev/i2c-1",
            0x40,
            0x00
        );

    }

    for(auto& joint: info_.joints) {
        ServoConfig config;
        if (auto it = joint.parameters.find("channel"); it != joint.parameters.end())
            config.channel = std::stoi(it->second);

        if (auto it = joint.parameters.find("min_angle"); it != joint.parameters.end())
            config.min_angle = std::stof(it->second);

        if (auto it = joint.parameters.find("max_angle"); it != joint.parameters.end())
            config.max_angle = std::stof(it->second);

        if (auto it = joint.parameters.find("offset_min"); it != joint.parameters.end())
            config.offset_min = std::stof(it->second);

        if (auto it = joint.parameters.find("offset_max"); it != joint.parameters.end())
            config.offset_max = std::stof(it->second);

        if (auto it = joint.parameters.find("min_us"); it != joint.parameters.end())
            config.min_us = std::stof(it->second);

        if (auto it = joint.parameters.find("inversed");
            it != joint.parameters.end())
        {
            config.inversed = (it->second == "true");
        }

        if (auto it = joint.parameters.find("angle_offset"); it != joint.parameters.end())
            config.angle_offset = std::stof(it->second);

        if (auto it = joint.parameters.find("max_us"); it != joint.parameters.end())
            config.max_us = std::stof(it->second);

        if (auto it = joint.parameters.find("PWM_PERIOD_US"); it != joint.parameters.end())
            config.PWM_PERIOD_US = std::stof(it->second);
RCLCPP_INFO(rclcpp::get_logger("ServoLoader"), "Servo Ch: %d | Angle: %.1f to %.1f | Offset: %.1f, %.1f | US: %.1f to %.1f | PWM: %.1f", config.channel, config.min_angle, config.max_angle, config.offset_min, config.offset_max, config.min_us, config.max_us, config.PWM_PERIOD_US);

        servos.push_back(Servo(*pca9685_dev_, config));

    }
    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn PCA9685Hardware::on_activate(const rclcpp_lifecycle::State &)
{
    pca9685_dev_->Pca9685_SetPrescale(
        servo_freq_,
        pca9685_osc_);

    pca9685_dev_->Pca9685_PwrMode(
        Pca9685::PCA9685_MODE_NORMAL);

    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn PCA9685Hardware::on_deactivate(const rclcpp_lifecycle::State &)
{
    return hardware_interface::CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::CommandInterface> PCA9685Hardware::export_command_interfaces()
{
    std::vector<hardware_interface::CommandInterface> interfaces;

    for (size_t i = 0; i < hw_commands_.size(); i++)
    {
        interfaces.emplace_back(
            info_.joints[i].name,
            hardware_interface::HW_IF_POSITION,
            &hw_commands_[i]);
    }

    return interfaces;
}

std::vector<hardware_interface::StateInterface> PCA9685Hardware::export_state_interfaces()
{
    std::vector<hardware_interface::StateInterface> interfaces;

    for (size_t i = 0; i < hw_states_.size(); i++)
    {
        interfaces.emplace_back(
            info_.joints[i].name,
            hardware_interface::HW_IF_POSITION,
            &hw_states_[i]);
    }

    return interfaces;
}

hardware_interface::return_type PCA9685Hardware::read(
    const rclcpp::Time &,
    const rclcpp::Duration &)
{
    hw_states_ = hw_commands_;

    return hardware_interface::return_type::OK;
}

hardware_interface::return_type PCA9685Hardware::write(
    const rclcpp::Time &,
    const rclcpp::Duration &)
{
    for (size_t i = 0; i < hw_commands_.size(); i++)
    {
        double angle_deg =
            hw_commands_[i] * 180.0 / M_PI;
        servos[i].set_angle(angle_deg);
    }

    return hardware_interface::return_type::OK;
}

}

PLUGINLIB_EXPORT_CLASS(
    ros2_pca9685::PCA9685Hardware,
    hardware_interface::SystemInterface
)