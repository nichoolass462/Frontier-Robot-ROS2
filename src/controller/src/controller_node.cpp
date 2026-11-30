#include <cstdio>
#include <termios.h>
#include <unistd.h>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "robot_interface/msg/move.hpp"

using namespace std::chrono_literals;

class bot_controller : public rclcpp::Node
{
  private:
    rclcpp::Publisher<robot_interface::msg::Move>::SharedPtr bot_controller_publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    struct termios old_settings;

    char get_key(){
      char key = 0;

      read(STDIN_FILENO, &key, 1);

      return key;
    }

    robot_interface::msg::Move get_message(){
      auto message = robot_interface::msg::Move();

      char key = get_key();
      switch(key){
        case 'w' :
          message.direction = message.DIRECTION_UP;
          message.name = message.NAME_UP;
          break;

        case 'a' :
          message.direction = message.DIRECTION_LEFT;
          message.name = message.NAME_LEFT;
          break;

        case 's' :
          message.direction = message.DIRECTION_DOWN;
          message.name = message.NAME_DOWN;
          break;

        case 'd' :
          message.direction = message.DIRECTION_RIGHT;
          message.name = message.NAME_RIGHT;
          break;

        case 'q' : message.direction = message.DIRECTION_QUIT; break;
        default: message.direction = message.STOP; break;
      }

      return message;
    }

    void send_message(){
      auto message = get_message();
      if(message.direction == message.DIRECTION_QUIT){
        RCLCPP_INFO(get_logger(), "Quitting...");
        rclcpp::shutdown();
        return;
      }

      if(message.direction != message.STOP){
        RCLCPP_INFO(this->get_logger(), "Movement : %s", message.name.c_str());
        bot_controller_publisher_->publish(message);
      }
    }

  public:
    bot_controller() : Node("bot_controller"){
      struct termios new_settings;

      tcgetattr(STDIN_FILENO, &old_settings);

      new_settings = old_settings;
      new_settings.c_lflag &= ~(ICANON | ECHO);
      new_settings.c_cc[VMIN] = 0;
      new_settings.c_cc[VTIME] = 0;

      tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

      bot_controller_publisher_ = 
        this->create_publisher<robot_interface::msg::Move>("movement", 10);

      timer_ = this->create_wall_timer(10ms, [this](){send_message();});
    }

    ~bot_controller() override{
      tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
    }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<bot_controller>());
  rclcpp::shutdown();
  
  return 0;
}
