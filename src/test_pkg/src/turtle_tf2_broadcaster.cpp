#include <rclcpp/rclcpp.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2/LinearMath/Quaternion.h>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <turtlesim/msg/pose.hpp>

std::string turtle_name;

class TurtleTF2Broadcaster : public rclcpp::Node {
public:
    TurtleTF2Broadcaster() : Node("turtle_tf2_broadcaster") {
        turtle_name = this->declare_parameter<std::string>("turtle", "turtle1");
        tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        sub_ = this->create_subscription<turtlesim::msg::Pose>(
            turtle_name + "/pose", 10,
            std::bind(&TurtleTF2Broadcaster::poseCallback, this, std::placeholders::_1));
    }

private:
    void poseCallback(const turtlesim::msg::Pose::SharedPtr msg) {
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp = this->get_clock()->now();
        t.header.frame_id = "world";
        t.child_frame_id = turtle_name;
        t.transform.translation.x = msg->x;
        t.transform.translation.y = msg->y;
        t.transform.translation.z = 0.0;
        tf2::Quaternion q;
        q.setRPY(0, 0, msg->theta);
        t.transform.rotation.x = q.x();
        t.transform.rotation.y = q.y();
        t.transform.rotation.z = q.z();
        t.transform.rotation.w = q.w();
        tf_broadcaster_->sendTransform(t);
    }

    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr sub_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TurtleTF2Broadcaster>());
    rclcpp::shutdown();
    return 0;
}