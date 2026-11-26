#include <chrono>
#include <memory>
#include <algorithm>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class WallFollower : public rclcpp::Node {
    public:
        WallFollower() : Node("wall_follower") {
            scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
            "scan", 10, std::bind(&WallFollower::scan_callback, this,
            std::placeholders::_1));
            cmd_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
        }

    private:
    void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg) {
        auto twist_msg = geometry_msgs::msg::Twist();
        int scan_size = msg->ranges.size();
        float front_dist = msg->ranges[0];
        for (int i = 0; i < 10; ++i) {
            if (i < scan_size && msg->ranges[i] < front_dist) 
                front_dist = msg->ranges[i];
            if (scan_size - 1 - i >= 0 && msg->ranges[scan_size - 1 - i] < front_dist) {
                front_dist = msg->ranges[scan_size - 1 - i];
            }
        }
        if (front_dist < 0.5) {
            twist_msg.linear.x = -0.1;
            twist_msg.angular.z = 0.5;
            RCLCPP_WARN(this->get_logger(), "Obstacle detected! Avoiding...");
        } else {
            twist_msg.linear.x = 0.2;
            twist_msg.angular.z = 0.0;
        }
        cmd_pub_->publish(twist_msg);
    }

    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_pub_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WallFollower>());
    rclcpp::shutdown();
    return 0;
}