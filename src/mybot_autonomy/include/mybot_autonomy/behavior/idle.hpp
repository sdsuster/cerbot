#pragma once

#include "mybot_autonomy/behavior/base.hpp"
#include <moveit/move_group_interface/move_group_interface.hpp>
#include "mybot_autonomy/controller/camera.hpp"
#include <queue>
#include <random>
#include <atomic>

namespace mybot_autonomy {
    class IdleBehaviour: public TimedBehavior
    {
    private:
        double waiting_duration_ = {0.0};
        CameraController &cam_controller_;
        std::queue<std::string> commands_ ;
        rclcpp::Logger logger = rclcpp::get_logger("idle_behaviour");
        std::shared_ptr<std::atomic<bool>> motion_done_ =
            std::make_shared<std::atomic<bool>>(false);
        bool motion_started_ = false;
        std::mt19937 gen_{std::random_device{}()};
        std::uniform_int_distribution<int> random_generator_{0, 1};
        void on_update(const Context& context) override;
        void push_command(std::string state);
        bool pop_command();
        void switch_state();
        void initiate_state();
        void initiate_command();
        void move_camera(double pan_degrees, double tilt_degrees);
        std::string current_state(){
            if (commands_.empty()) {
                return STATE_STOP;
            }
            return commands_.front();
        }

    public:

        inline static const std::string STATE_MOVING_RIGHT = "MOVING_RIGHT";
        inline static const std::string STATE_MOVING_LEFT = "MOVING_LEFT";
        inline static const std::string STATE_MOVING_CENTER = "MOVING_CENTER";
        inline static const std::string STATE_WAITING = "WAITING";
        inline static const std::string STATE_STOP = "STOP";
        inline static const std::string STATE_RESTART = "RESTART";
        
        explicit IdleBehaviour(CameraController& controller);
        ~IdleBehaviour() override;
        void waiting();
        void moving_right();
        void moving_left();
        void moving_center();
        void start() override;
        void stop() override;
        // void update(const Context& context) override;
    };
    
}