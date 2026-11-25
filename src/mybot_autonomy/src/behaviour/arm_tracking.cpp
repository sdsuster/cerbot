#include "mybot_autonomy/behavior/arm_tracking.hpp"

namespace mybot_autonomy {
    ArmTrackingBehavior::ArmTrackingBehavior(CameraController& controller, CameraConfig& cam_config): cam_controller_(controller), cam_config_(cam_config){
    }

    
    void ArmTrackingBehavior::on_update(const Context& context)
    {
        if(context.detected_arms.detected_arms.empty()){
            cam_controller_.stopTracking();
            return;
        }
        int x = context.detected_arms.detected_arms[0].x;
        int y = context.detected_arms.detected_arms[0].y;


        // if((abs(abs(x) - abs(last_x) ) + abs(abs(y) - abs(last_y))) >= 20) {


        //     cam_controller_.trackTarget(, double target_y)

        // }
        double error_x = cam_config_.center_x - x;
        double error_y = cam_config_.center_y - y;

        cam_controller_.trackTarget(error_x, error_y);


    }
    
    void ArmTrackingBehavior::start()
    {
        
    }
    
    void ArmTrackingBehavior::stop()
    {
        
    }
    
}