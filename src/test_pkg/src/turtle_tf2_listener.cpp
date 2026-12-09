#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/transform_listener.h>
#include <tf2_ros/buffer.h>
#include <geometry_msgs/msg/twist.hpp>
#include <cmath>

class TurtleTF2Listener : public rclcpp::Node {
public:
    TurtleTF2Listener() : Node("turtle_tf2_listener") {
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
        cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("turtle2/cmd_vel", 10);
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&TurtleTF2Listener::timerCallback, this));
    }

private:
    void timerCallback() {
    if (!tf_buffer_->canTransform("turtle2", "turtle1", tf2::TimePointZero, tf2::durationFromSec(0.0))) {
        return;
    }

    try {
        auto transform = tf_buffer_->lookupTransform("turtle2", "turtle1", tf2::TimePointZero);
        
        geometry_msgs::msg::Twist vel_msg;
        vel_msg.linear.x = 0.5 * sqrt(
            pow(transform.transform.translation.x, 2) +
            pow(transform.transform.translation.y, 2));
        vel_msg.angular.z = 3.0 * atan2(
            transform.transform.translation.y,
            transform.transform.translation.x);
        cmd_vel_pub_->publish(vel_msg);
    } catch (tf2::TransformException& ex) {
        RCLCPP_WARN(this->get_logger(), "%s", ex.what());
    }
}

    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TurtleTF2Listener>());
    rclcpp::shutdown();
    return 0;
}