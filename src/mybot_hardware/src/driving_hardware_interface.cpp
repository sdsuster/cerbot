#include "mybot_hardware/driving_hardware_interface.hpp"
#include "pluginlib/class_list_macros.hpp"
#include <random>
namespace mybot_hardware{
    DrivingHardwareInterface::DrivingHardwareInterface(){

    }
    hardware_interface::CallbackReturn DrivingHardwareInterface::on_init(const hardware_interface::HardwareComponentInterfaceParams &params)
    {
        
        if (SystemInterface::on_init(params) !=
            hardware_interface::CallbackReturn::SUCCESS)
        {
            return hardware_interface::CallbackReturn::ERROR;
        }
        if (info_.joints.size() != 6)
        {
            RCLCPP_ERROR(
            get_logger(),
            "DrivingHardwareInterface::on_init() - Failed to initialize, "
            "because the number of joints %ld is not 4.",
            info_.joints.size());
            return hardware_interface::CallbackReturn::ERROR;
        }
        
        for(auto joint: info_.joints) {
            bool isSteering = false;
            if(joint.parameters.count("type")){
                isSteering = joint.parameters.at("type") == "steer";
            }
            joints.emplace_back(JoinData(joint.name, isSteering, joint.command_interfaces));
            
        }

        this->steering_channel = std::stoi(info_.hardware_parameters["steering_channel"]);

        return hardware_interface::CallbackReturn::SUCCESS;
    }
    hardware_interface::CallbackReturn DrivingHardwareInterface::on_configure(const rclcpp_lifecycle::State &previous_state)
    {
        RCLCPP_INFO(get_logger(), "Configuring ...please wait...");

        // reset values always when configuring hardware
        for (const auto & [name, descr] : joint_state_interfaces_)
        {
            set_state(name, 0.0);
        }
        for (const auto & [name, descr] : joint_command_interfaces_)
        {
            set_command(name, 0.0);
        }

        // servo = std::make_unique<mybot_driver::Servo>(steering_channel);

        RCLCPP_INFO(get_logger(), "Successfully configured!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }
    hardware_interface::CallbackReturn DrivingHardwareInterface::on_activate(const rclcpp_lifecycle::State &previous_state)
    {
        previous_state;
        return hardware_interface::CallbackReturn::SUCCESS;
    }
    hardware_interface::CallbackReturn DrivingHardwareInterface::on_deactivate(const rclcpp_lifecycle::State &previous_state)
    {
        previous_state;
        return hardware_interface::CallbackReturn::SUCCESS;
    }
    hardware_interface::return_type DrivingHardwareInterface::read(
        const rclcpp::Time & time,
        const rclcpp::Duration & period)
    {
        (void)time;
        (void)period;

        std::stringstream ss;
        ss << "Reading states:";

        for (const auto & joint : joints)
        {
            for(const auto & cmd: joint.commands){
                if(joint.role == RoleType::STEER) {
                    set_state(joint.name + "/" + cmd.name, 0.35);
                }
                // Simulate RRBot's movement
                // auto new_value = get_state(name) + (get_command(name) - get_state(name)) / hw_slowdown_;
                // set_state(name, 0.35);
                ss << std::fixed << std::setprecision(2) << std::endl
                << "\t" << 0.0 << " for joint '" << cmd.name << "'";
                // break;
            }
        }
        RCLCPP_INFO_THROTTLE(get_logger(), *get_clock(), 500, "%s", ss.str().c_str());

        return hardware_interface::return_type::OK;
    }
    hardware_interface::return_type DrivingHardwareInterface::write(
            const rclcpp::Time & time,
            const rclcpp::Duration & period)
        {

        time;
        period;
        std::stringstream ss;
        ss << "Writing commands:";

        // for (const auto & [name, descr] : joint_command_interfaces_)
        // {
        //     // Simulate sending commands to the hardware
        //     ss << std::fixed << std::setprecision(2) << std::endl
        //     << "\t" << get_command(name) << " for joint '" << name << "'";
        //     break;
        // }
        // RCLCPP_INFO_THROTTLE(get_logger(), "Write angle 130");
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dist(90.0, 130.0);

        double random_value = dist(gen);
        // servo->set_angle(random_value);
        return hardware_interface::return_type::OK;
    }
}

PLUGINLIB_EXPORT_CLASS(
    mybot_hardware::DrivingHardwareInterface,
    hardware_interface::SystemInterface
)