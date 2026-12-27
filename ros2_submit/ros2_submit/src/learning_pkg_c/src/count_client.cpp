#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_interfaces/action/count_up.hpp"
#include <iostream>
#include <memory>

using CountUp = my_interfaces::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ClientGoalHandle<CountUp>;

class CountUpClient : public rclcpp::Node
{
public:
  CountUpClient() : Node("count_up_client")
  {
    client_ = rclcpp_action::create_client<CountUp>(this, "count_up");
  }

  void send_goal(int target)
  {
    if (!client_->wait_for_action_server(std::chrono::seconds(5))) {
      RCLCPP_ERROR(this->get_logger(), "等待 Action 服务端超时");
      rclcpp::shutdown();
      return;
    }

    CountUp::Goal goal_msg;
    goal_msg.target = target;

    rclcpp_action::Client<CountUp>::SendGoalOptions options;

    options.goal_response_callback =
      [this](const GoalHandleCountUp::SharedPtr & goal_handle) {
        if (!goal_handle) {
          std::cout << "目标被拒绝" << std::endl;
          rclcpp::shutdown();
        } else {
          std::cout << "目标已被接受" << std::endl;
        }
      };

    options.feedback_callback =
      [this, target](GoalHandleCountUp::SharedPtr goal_handle,
                     const std::shared_ptr<const CountUp::Feedback> feedback) {
        (void)goal_handle;
        static int feedback_count = 0;
        feedback_count++;
        std::cout << "收到反馈: current_count=" << feedback->current_count << std::endl;

        // 进阶要求：target>5 时，收到第3次反馈后主动取消
        if (target > 5 && feedback_count == 3) {
          std::cout << "收到第3次反馈，主动发起取消请求..." << std::endl;
          client_->async_cancel_goal(goal_handle);
        }
      };

    options.result_callback =
      [this](const GoalHandleCountUp::WrappedResult & result) {
        switch (result.code) {
          case rclcpp_action::ResultCode::SUCCEEDED:
            std::cout << "最终状态: SUCCEEDED, final_count="
                      << result.result->final_count << std::endl;
            break;
          case rclcpp_action::ResultCode::CANCELED:
            std::cout << "最终状态: CANCELED, 实际计数="
                      << result.result->final_count << std::endl;
            break;
          default:
            std::cout << "最终状态: ABORTED/UNKNOWN" << std::endl;
            break;
        }
        rclcpp::shutdown();
      };

    RCLCPP_INFO(this->get_logger(), "发送目标: target=%d", target);
    client_->async_send_goal(goal_msg, options);
  }

private:
  rclcpp_action::Client<CountUp>::SharedPtr client_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  int target = 0;
  std::cout << "请输入目标数字: ";
  if (!(std::cin >> target)) {
    std::cerr << "输入无效" << std::endl;
    rclcpp::shutdown();
    return 1;
  }

  auto node = std::make_shared<CountUpClient>();
  node->send_goal(target);

  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}