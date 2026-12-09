#include <rclcpp/rclcpp.hpp>
#include <turtlesim/srv/spawn.hpp>

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("turtle_spawner");
    
    auto client = node->create_client<turtlesim::srv::Spawn>("/spawn");
    client->wait_for_service();
    
    auto request = std::make_shared<turtlesim::srv::Spawn::Request>();
    request->x = 4.0;
    request->y = 2.0;
    request->theta = 0.0;
    request->name = "turtle2";
    
    auto result = client->async_send_request(request);
    if (rclcpp::spin_until_future_complete(node, result) == rclcpp::FutureReturnCode::SUCCESS) {
        RCLCPP_INFO(node->get_logger(), "Spawned turtle2 at (4, 2) with orientation 0");
    } else {
        RCLCPP_ERROR(node->get_logger(), "Failed to spawn turtle2");
    }
    
    rclcpp::shutdown();
    return 0;
}