#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/transform_listener.h>
#include <tf2_ros/buffer.h>
#include <geometry_msgs/msg/transform_stamped.hpp>

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("turtlebot3_tf_monitor");

    tf2_ros::Buffer tf_buffer(node->get_clock());
    tf2_ros::TransformListener tf_listener(tf_buffer);

    rclcpp::Rate rate(10.0); // 10 Hz

    while (rclcpp::ok()) {
        try {
            geometry_msgs::msg::TransformStamped transform;
            transform = tf_buffer.lookupTransform(
            // "base_link", "base_scan", tf2::TimePointZero);
            "odom", "base_footprint", tf2::TimePointZero);
            RCLCPP_INFO(node->get_logger(),
            // "TurtleBot3 'base_link' position in 'base_scan' frame: "
            // "x = %f, y = %f, z = %f",
            "TurtleBot3 'odom' position in 'base_footprint' frame: "
            "x = %f, y = %f, z = %f",
            transform.transform.translation.x,
            transform.transform.translation.y,
            transform.transform.translation.z);
        }

        catch (tf2::TransformException &ex) {
            RCLCPP_WARN(node->get_logger(), "%s", ex.what());
        }

        rclcpp::spin_some(node);
        rate.sleep();
    }

    rclcpp::shutdown();
    return 0;
}