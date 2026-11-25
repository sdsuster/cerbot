#include "mybot_autonomy/behavior/idle.hpp"
namespace mybot_autonomy{
    
    IdleBehaviour::IdleBehaviour(CameraController& controller): cam_controller_(controller)
    {
    }
    
    IdleBehaviour::~IdleBehaviour()
    {
        
    }

    void IdleBehaviour::push_command(std::string state){

    }
    bool IdleBehaviour::pop_command(){
        
        commands_.pop();
        // if(empty) {
        //     current_state_ 
        // }
        return commands_.empty();
    }

    void IdleBehaviour::initiate_command() {

        std::queue<std::string> empty;
        commands_.swap(empty);

        int v = random_generator_(gen_);
        if(v == 0) {
            commands_.push(STATE_MOVING_LEFT) ;
            commands_.push(STATE_WAITING);
            commands_.push(STATE_MOVING_RIGHT);
            commands_.push(STATE_WAITING);
        } else {

            commands_.push(STATE_MOVING_RIGHT) ;
            commands_.push(STATE_WAITING);
            commands_.push(STATE_MOVING_LEFT);
            commands_.push(STATE_WAITING);
        }
        commands_.push(STATE_MOVING_CENTER);
        commands_.push(STATE_WAITING);
        commands_.push(STATE_WAITING);
        commands_.push(STATE_WAITING);
        commands_.push(STATE_WAITING);
        commands_.push(STATE_WAITING);
        commands_.push(STATE_RESTART);

    }
    
    void IdleBehaviour::start()
    {
        BaseBehavior::start();
        initiate_command();
        initiate_state();
        RCLCPP_INFO(logger, "Start: %i", commands_.size());
    }
    
    void IdleBehaviour::stop()
    {
        BaseBehavior::stop();

        std::queue<std::string> empty;
        commands_.swap(empty);
        
    }
    void IdleBehaviour::initiate_state(){
        const std::string cur_state = current_state();
        if(cur_state == STATE_WAITING){
            waiting_duration_ = 2.0;
        }
    }
    void IdleBehaviour::switch_state() 
    {
        if(commands_.empty())
            return;
        

        if(pop_command()){
            return;
        }
        
        initiate_state();
        RCLCPP_INFO(logger, "Switch to %s, Commands Left: %i", current_state().c_str(), commands_.size());
    }

    void IdleBehaviour::waiting()
    {
        waiting_duration_ -= dt_;
        if(waiting_duration_ <= 0.0)
            switch_state();

        // RCLCPP_INFO(logger, "Waiting: %lf", waiting_duration_);
    }
    
    void IdleBehaviour::on_update(const Context& context)
    {
        const std::string curstate = current_state();
        if(curstate == STATE_STOP) 
            return;

        if(curstate == STATE_WAITING) {
            waiting();
            return;
        } else if (curstate == STATE_MOVING_LEFT) {
            moving_left();
        } else if (curstate == STATE_MOVING_RIGHT) {
            moving_right();
        } else if (curstate == STATE_MOVING_CENTER) {
            moving_center();
        } else if (curstate == STATE_RESTART) {
            start();
        }
    }
    
    void IdleBehaviour::moving_left()
    {
        // RCLCPP_INFO(logger, "Moving Left");
        move_camera(65, 55);
    }
    
    void IdleBehaviour::moving_right()
    {
        // RCLCPP_INFO(logger, "Moving Right");
        move_camera(-65, 55);

    }

    void IdleBehaviour::moving_center()
    {
        move_camera(0, 55);
    }

    void IdleBehaviour::move_camera(double pan_degrees, double tilt_degrees)
    {
        if (!motion_started_)
        {
            cam_controller_.joint_pan(.1);
            return;
            motion_started_ = true;
            motion_done_->store(false);
            const auto completion = motion_done_;
            const auto behavior_logger = logger;

            const bool submitted = cam_controller_.move_to_async(
                pan_degrees,
                tilt_degrees,
                [completion, behavior_logger](
                    CameraController::MoveStatus status,
                    const std::string& detail) {
                    if (status == CameraController::MoveStatus::Failed ||
                        status == CameraController::MoveStatus::Rejected)
                    {
                        RCLCPP_WARN(behavior_logger, "Camera move status: %s", detail.c_str());
                    }
                    else
                    {
                        // RCLCPP_INFO(behavior_logger, "Camera move status: %s", detail.c_str());
                    }

                    if (status == CameraController::MoveStatus::Succeeded ||
                        status == CameraController::MoveStatus::Failed ||
                        status == CameraController::MoveStatus::Rejected)
                    {
                        completion->store(true);
                    }
                }
            );
            return;

            if (!submitted)
            {
                motion_done_->store(true);
            }
        }

        if (motion_done_->exchange(false))
        {
            motion_started_ = false;
            switch_state();
        }
    }
    // void IdleBehaviour::update(const Context& context)
    // {
    //     BaseBehavior::update(context);
    // }
    
}