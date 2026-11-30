#include "rclcpp/rclcpp.hpp"
#include "robot_interface/msg/move.hpp"

#include "robot/bot_controls.hpp"

#include <cstdio>
#include <memory>
#include <optional>

class robot_node : public rclcpp::Node
{
    private:
        rclcpp::Subscription<robot_interface::msg::Move>::SharedPtr subscriber_;
        Robot robot;

        void move_robot(const robot_interface::msg::Move &msg){
            if(auto dir = move_where(msg)){
                robot.move(*dir);
                std::cout << "\x1B[2J\x1B[H";
                robot.print();
            }
        }

        std::optional<Direction> move_where(const robot_interface::msg::Move &msg){
            switch(msg.direction){
                case msg.DIRECTION_UP: return Direction::UP;
                case msg.DIRECTION_DOWN: return Direction::DOWN;
                case msg.DIRECTION_LEFT: return Direction::LEFT;
                case msg.DIRECTION_RIGHT: return Direction::RIGHT;
                default: return std::nullopt;
            }
        }

    public:
        robot_node() : Node("robot_node"){
            auto message = [this](const robot_interface::msg::Move &msg){
                move_robot(msg);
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