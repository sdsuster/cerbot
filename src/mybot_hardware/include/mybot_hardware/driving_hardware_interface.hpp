#ifndef MYBOT_DRIVING_HARDWARE_H
#define MYBOT_DRIVING_HARDWARE_H


#include "hardware_interface/system_interface.hpp"
#include <string>
#include <vector>
#include "mybot_driver/servo.hpp"

namespace mybot_hardware{

    

    enum RoleType {
        STEER,
        TRACTION
    };
    struct JoinData{
        std::string name;
        RoleType role;
        std::vector<hardware_interface::InterfaceInfo> commands;

        JoinData(std::string name,  bool isSteering,std::vector<hardware_interface::InterfaceInfo> commands ){
            this->name = name;
            this->role = isSteering?RoleType::STEER : RoleType::TRACTION;
            this->commands = commands;
        }
    };
    class DrivingHardwareInterface: public hardware_interface::SystemInterface{
    public:
        DrivingHardwareInterface();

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
        std::vector<JoinData> joints;
        int steering_channel = 0;
        mybot_driver::Servo servo = mybot_driver::Servo(15);
    };

    

}

#endif