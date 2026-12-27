#include "rclcpp/rclcpp.hpp"
#include "my_interfaces/msg/num_msg.hpp"
#include <chrono>

using namespace std::chrono_literals;

class NumPublisher : public rclcpp::Node
{
public:
  NumPublisher() : Node("num_publisher"), count_(0)
  {
    publisher_ = this->create_publisher<my_interfaces::msg::NumMsg>("num_topic", 10);
    timer_ = this->create_wall_timer(
      1s, std::bind(&NumPublisher::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto msg = my_interfaces::msg::NumMsg();
    msg.num1 = 10 + count_;
    msg.num2 = 20 + count_;
    count_++;

    RCLCPP_INFO(this->get_logger(), "发布: num1=%d, num2=%d", msg.num1, msg.num2);
    publisher_->publish(msg);
  }

  rclcpp::Publisher<my_interfaces::msg::NumMsg>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  int count_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<NumPublisher>());
  rclcpp::shutdown();
  return 0;
}