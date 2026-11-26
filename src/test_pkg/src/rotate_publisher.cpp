#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class RotatePublisher : public rclcpp::Node {
    public:
        RotatePublisher() : Node("rotate_publisher") {
            publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
            timer_ = this->create_wall_timer(
            100ms, std::bind(&RotatePublisher::timer_callback, this));
            RCLCPP_INFO(this->get_logger(), "Rotate Publisher Started. Publishing velocity...");
        }

    private:
        void timer_callback() {
            auto twist_msg = geometry_msgs::msg::Twist();
            twist_msg.linear.x = 1.0;
            twist_msg.angular.z = 1.0;
            RCLCPP_INFO(this->get_logger(), "Publishing: linear.x = %.2f, angular.z = %.2f",
            twist_msg.linear.x, twist_msg.angular.z);
            publisher_->publish(twist_msg);
        }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<RotatePublisher>());
    rclcpp::shutdown();
    return 0;
}