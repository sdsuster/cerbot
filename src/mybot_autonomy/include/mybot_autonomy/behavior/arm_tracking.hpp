#pragma once


#include "mybot_autonomy/behavior/base.hpp"
#include "mybot_autonomy/controller/camera.hpp"

namespace mybot_autonomy {
    class ArmTrackingBehavior: public BaseBehavior
    {
    private:
        CameraController &cam_controller_;
        double last_x = -30.0;
        double last_y = -30.0;
        CameraConfig cam_config_;
        void on_update(const Context& context) override;

    public:

        
        explicit ArmTrackingBehavior(CameraController& controller,CameraConfig& config);
        void start() override;
        void stop() override;
        // void update(const Context& context) override;
    };
    
}