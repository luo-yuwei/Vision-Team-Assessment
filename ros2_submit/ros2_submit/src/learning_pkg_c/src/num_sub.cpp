#include "rclcpp/rclcpp.hpp"
#include "my_interfaces/msg/num_msg.hpp"

class NumSubscriber : public rclcpp::Node
{
public:
  NumSubscriber() : Node("num_subscriber")
  {
    subscription_ = this->create_subscription<my_interfaces::msg::NumMsg>(
      "num_topic", 10,
      std::bind(&NumSubscriber::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const my_interfaces::msg::NumMsg::SharedPtr msg) const
  {
    int result = msg->num1 + msg->num2;
    RCLCPP_INFO(this->get_logger(), "收到: num1=%d, num2=%d, 结果=%d",
                msg->num1, msg->num2, result);
  }

  rclcpp::Subscription<my_interfaces::msg::NumMsg>::SharedPtr subscription_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<NumSubscriber>());
  rclcpp::shutdown();
  return 0;
}