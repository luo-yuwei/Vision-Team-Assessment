#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_interfaces/action/count_up.hpp"
#include <chrono>
#include <thread>
#include <memory>

using CountUp = my_interfaces::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ServerGoalHandle<CountUp>;

class CountUpServer : public rclcpp::Node
{
public:
  CountUpServer() : Node("count_up_server")
  {
    action_server_ = rclcpp_action::create_server<CountUp>(
      this,
      "count_up",
      std::bind(&CountUpServer::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&CountUpServer::handle_cancel, this, std::placeholders::_1),
      std::bind(&CountUpServer::handle_accepted, this, std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "CountUp Action 服务端已启动，Action 名: /count_up");
  }

private:
  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const CountUp::Goal> goal)
  {
    (void)uuid;
    if (goal->target <= 0) {
      RCLCPP_WARN(this->get_logger(), "拒绝目标: target=%d (必须大于0)", goal->target);
      return rclcpp_action::GoalResponse::REJECT;
    }
    RCLCPP_INFO(this->get_logger(), "接受目标: target=%d", goal->target);
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_cancel(
    const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    (void)goal_handle;
    RCLCPP_INFO(this->get_logger(), "收到取消请求");
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_accepted(const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    std::thread([this, goal_handle]() { execute(goal_handle); }).detach();
  }

  void execute(const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<CountUp::Feedback>();
    auto result = std::make_shared<CountUp::Result>();

    int last_count = 0;
    for (int i = 1; i <= goal->target; ++i) {
      if (goal_handle->is_canceling()) {
        result->final_count = last_count;
        goal_handle->canceled(result);
        RCLCPP_INFO(this->get_logger(), "计数已取消，实际计数: %d", last_count);
        return;
      }

      last_count = i;
      feedback->current_count = i;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(this->get_logger(), "反馈当前计数: %d", i);

      std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (goal_handle->is_canceling()) {
      result->final_count = last_count;
      goal_handle->canceled(result);
      RCLCPP_INFO(this->get_logger(), "计数已取消，实际计数: %d", last_count);
      return;
    }

    result->final_count = goal->target;
    goal_handle->succeed(result);
    RCLCPP_INFO(this->get_logger(), "计数完成，最终结果: %d", result->final_count);
  }

  rclcpp_action::Server<CountUp>::SharedPtr action_server_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CountUpServer>());
  rclcpp::shutdown();
  return 0;
}