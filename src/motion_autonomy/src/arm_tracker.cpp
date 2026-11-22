#include <functional>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "shared_interfaces/msg/detected_object.hpp"

using namespace std::chrono_literals;

class DetectedArmSubscriber : public rclcpp::Node
{
  public:
    DetectedArmSubscriber()
    : Node("detected_arm_subcriber")
    {
        this->declare_parameter(this->ARM_TRACKER_TOPIC, "detected_arms");
        this->declare_parameter("camera.image_width", 640);
        this->declare_parameter("camera.image_height", 480);
        this->declare_parameter<std::vector<double>>(
            "camera.K",
            {
                822.317, 0.0, 319.495,
                0.0, 822.317, 242.502,
                0.0, 0.0, 1.0
            }
        );

        this->declare_parameter<std::vector<double>>("camera.D", {-0.0449369, 1.17277,0, 0, -3.63244});

        this->image_width = this->get_parameter("camera.image_width").as_int();
        this->image_height = this->get_parameter("camera.image_height").as_int();

        this->K = this->get_parameter("camera.K").as_double_array();
        this->D = this->get_parameter("camera.D").as_double_array();
        



        std::string topic = this->get_parameter(ARM_TRACKER_TOPIC).as_string();
    
      subscription_ = this->create_subscription<shared_interfaces::msg::DetectedObject>(
      topic, 15, std::bind(&DetectedArmSubscriber::topic_callback, this, std::placeholders::_1));
    }

  private:
    const std::string ARM_TRACKER_TOPIC = "arm_tracker_topic";
    int image_width = 640;
    int image_height = 480;
    int cx = image_width/2;
    int cy = image_height/2;
    int focal_len = 4;
    std::vector<double> K ;
    std::vector<double> D ;
    void set_image_width(int val) {
        image_width = val;
        cx = image_width/2;
    }
    void set_image_height(int val) {
        image_height = val;
        cx = image_height/2;
    }
    void topic_callback(const shared_interfaces::msg::DetectedObject msg) const
    {
      if(msg.detected_arms.size() == 0)
        return;
        
      auto obj = msg.detected_arms[0];
      auto [a, b] = pixelToAngularError(obj.x, obj.y);

      
        RCLCPP_INFO(
            this->get_logger(),
            "Yaw error: %.4f rad (%.2f deg), Pitch error: %.4f rad (%.2f deg)",
            a, a * 180.0 / M_PI,
            b, b * 180.0 / M_PI
        );

    }
    rclcpp::Subscription<shared_interfaces::msg::DetectedObject>::SharedPtr subscription_;

    double getfx() const {return K[0];}
    double getfy() const {return K[4];}
    double getcx() const { return K[2]; }
    double getcy() const { return K[5]; }


    std::pair<double, double> pixelToAngularError(
        double u,
        double v) const
    {
        const double error_x = u - getcx();
        const double error_y = getcy() - v;

        const double yaw_error = std::atan2(error_x, getfx());
        const double pitch_error = std::atan2(error_y, getfy());

        return {yaw_error, pitch_error};
    }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DetectedArmSubscriber>());
  rclcpp::shutdown();
  return 0;
}