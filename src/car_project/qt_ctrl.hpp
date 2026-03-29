#ifndef QT_CTRL_HPP
#define QT_CTRL_HPP

#include <QWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>

using Twist = geometry_msgs::msg::Twist;

class Qt_Ctrl : public QWidget
{
    Q_OBJECT  

public:
    explicit Qt_Ctrl (QWidget *parent = nullptr);
    ~Qt_Ctrl();

private slots:
  
    void onSendClicked();

private:
    // 初始化UI界面
    void initUI();
    // 发布ROS2速度指令
    void publishCommand(double linear_x, double angular_z);

    // UI操作
    QLineEdit* input_cmd_;    // 指令输入框
    QPushButton* send_btn_;   // 发送按钮
    QTextEdit* log_text_;     // 日志显示框

    // ROS2节点和发布者
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<Twist>::SharedPtr publisher_;
};

#endif // QT_COMMAND_PANEL_HPP