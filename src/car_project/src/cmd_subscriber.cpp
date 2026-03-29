#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>

// 速度指令类
using Twist = geometry_msgs::msg::Twist;

class CmdSubscriberNode : public rclcpp::Node
{
public:
    CmdSubscriberNode() : Node("cmd_subscriber")
    {
        // 订阅者，监听/cmd_vel话题
        subscriber_ = this->create_subscription<Twist>(
            "/cmd_vel", 10,
            std::bind(&CmdSubscriberNode::cmdCallback, this, std::placeholders::_1)
        );
        RCLCPP_INFO(this->get_logger(), "指令接收节点已启动，正在监听/cmd_vel话题...");
    }

private:
    // 回调函数
    void cmdCallback(const Twist::SharedPtr msg) const
    {
        RCLCPP_INFO(this->get_logger(),
            "线速度x: %.2f m/s | 角速度z: %.2f rad/s",
            msg->linear.x, msg->angular.z);
    }

    // 订阅者
    rclcpp::Subscription<Twist>::SharedPtr subscriber_;
};

int main(int argc, char *argv[])
{
    // 初始化ROS2
    rclcpp::init(argc, argv);
    // 运行节点
    rclcpp::spin(std::make_shared<CmdSubscriberNode>());
    // 关闭ROS2
    rclcpp::shutdown();
    return 0;
}