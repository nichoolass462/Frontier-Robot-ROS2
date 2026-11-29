#include "rclcpp/rclcpp.hpp"
#include "robot_interface/msg/move.hpp"
#include <cstdio>
#include <memory>

class robot_node : public rclcpp::Node
{
    private:
        rclcpp::Subscription<robot_interface::msg::Move>::SharedPtr subscriber_;

    public:
        robot_node() : Node("robot_node"){
            auto message = [this](const robot_interface::msg::Move &msg){
                RCLCPP_INFO_STREAM(this->get_logger(), "Message : " << msg.name.c_str());
            };

            subscriber_ = this->create_subscription<robot_interface::msg::Move>(
            "movement", 10, message);
        }
};

int main(int argc, char* argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<robot_node>());
    rclcpp::shutdown();
    return 0;
}