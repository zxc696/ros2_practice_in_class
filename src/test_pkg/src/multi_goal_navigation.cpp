#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <nav2_msgs/action/navigate_to_pose.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

using NavigateToPose = nav2_msgs::action::NavigateToPose;
using GoalHandleNavigateToPose = rclcpp_action::ClientGoalHandle<NavigateToPose>;

bool navigateToGoal(
    rclcpp_action::Client<NavigateToPose>::SharedPtr ac,
    rclcpp::Node::SharedPtr node,
    double x, double y, double w){
        
    auto goal_msg = NavigateToPose::Goal();
    goal_msg.pose.header.frame_id = "map";
    goal_msg.pose.header.stamp = node->now();
    goal_msg.pose.pose.position.x = x;
    goal_msg.pose.pose.position.y = y;
    goal_msg.pose.pose.orientation.w = w;

    RCLCPP_INFO(node->get_logger(), "Sending goal: x=%f, y=%f, w=%f", x, y, w);

    auto send_goal_options = rclcpp_action::Client<NavigateToPose>::SendGoalOptions();
    auto goal_handle_future = ac->async_send_goal(goal_msg, send_goal_options);

    if (rclcpp::spin_until_future_complete(node, goal_handle_future) !=
        rclcpp::FutureReturnCode::SUCCESS)
    {
        RCLCPP_ERROR(node->get_logger(), "Send goal call failed");
        return false;
    }

    auto goal_handle = goal_handle_future.get();
    if (!goal_handle) {
        RCLCPP_ERROR(node->get_logger(), "Goal was rejected by server");
        return false;
    }

    auto result_future = ac->async_get_result(goal_handle);
    if (rclcpp::spin_until_future_complete(node, result_future) !=
        rclcpp::FutureReturnCode::SUCCESS)
    {
        RCLCPP_ERROR(node->get_logger(), "Get result call failed");
        return false;
    }

    auto wrapped_result = result_future.get();
    if (wrapped_result.code == rclcpp_action::ResultCode::SUCCEEDED) {
        RCLCPP_INFO(node->get_logger(), "Goal reached successfully!");
        return true;
    } else {
        RCLCPP_WARN(node->get_logger(), "Failed to reach the goal.");
        return false;
    }
}

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("multi_goal_navigation");

    auto ac = rclcpp_action::create_client<NavigateToPose>(node, "navigate_to_pose");

    RCLCPP_INFO(node->get_logger(), "Waiting for navigate_to_pose action server...");
    ac->wait_for_action_server();
    RCLCPP_INFO(node->get_logger(), "Connected to navigate_to_pose server");

    // 請同學依照topic 指定四個目標點並將pose進行更改
    std::vector<std::tuple<double, double, double>> goals = {
        {1.7, -0.5, 0.113},     // 目標點 1
        {1.7, 0.5, 0.825},       // 目標點 2
        {-1.8, 0.5, -0.878},    // 目標點 3
        {-1.8, -0.5, -0.491}   // 目標點 4
    };

    for (size_t i = 0; i < goals.size(); ++i) {
        double x = std::get<0>(goals[i]);
        double y = std::get<1>(goals[i]);
        double w = std::get<2>(goals[i]);
        RCLCPP_INFO(node->get_logger(), "Navigating to goal %zu/%zu", i + 1, goals.size());
        if (!navigateToGoal(ac, node, x, y, w)) {
            RCLCPP_WARN(node->get_logger(), "Skipping to the next goal...");
        }
    }

    RCLCPP_INFO(node->get_logger(), "Multi-goal navigation completed!");
    rclcpp::shutdown();
    return 0;
}