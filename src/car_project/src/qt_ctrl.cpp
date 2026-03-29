#include "qt_ctrl.hpp"

Qt_Ctrl::Qt_Ctrl(QWidget *parent)
  : QWidget(parent)
{
    // 初始化ROS2
    rclcpp::init(0, nullptr);
    node_ = rclcpp::Node::make_shared("qt_cmd_publisher");
    // 创建发布者
    publisher_ = node_->create_publisher<Twist>("/cmd_vel", 10);

    // 初始化UI界面
    initUI();
}

Qt_Ctrl::~Qt_Ctrl()
{
    // 关闭ROS2节点
    rclcpp::shutdown();
}

void Qt_Ctrl::initUI()
{
    setWindowTitle("小车指令控制面板");
    setFixedSize(500, 400);

    auto layout = new QVBoxLayout(this);

    // 初始化输入框
    input_cmd_ = new QLineEdit();
    input_cmd_->setPlaceholderText("请输入指令：前进/后退/左转/右转/停止");
    input_cmd_->setStyleSheet("padding: 8px; font-size: 14px;");

    // 初始化发送按钮
    send_btn_ = new QPushButton("发送指令");
    send_btn_->setStyleSheet("padding: 10px; font-size: 14px; background-color: #409EFF; color: white; border: none; border-radius: 4px;");

    // 初始化日志框
    log_text_ = new QTextEdit();
    log_text_->setReadOnly(true);
    log_text_->setStyleSheet("font-size: 13px;");

    layout->addWidget(input_cmd_);
    layout->addWidget(send_btn_);
    layout->addWidget(log_text_);

    connect(send_btn_, &QPushButton::clicked, this, &Qt_Ctrl::onSendClicked);
}

void Qt_Ctrl::onSendClicked()
{
    QString cmd_text = input_cmd_->text().trimmed();
  
    if (cmd_text.isEmpty())
    {
        log_text_->append("请输入有效指令！");
        return;
    }

    // 文字转速度值
    double linear_x = 0.0;   
    double angular_z = 0.0;  
    QString log_desc;         

    if (cmd_text == "前进")
    {
        linear_x = 1.0;
        log_desc = "发送指令：前进 | 小车以1.0m/s向前直线行驶";
    }
    else if (cmd_text == "后退")
    {
        linear_x = -1.0;
        log_desc = "发送指令：后退 | 小车以1.0m/s向后直线行驶";
    }
    else if (cmd_text == "左转")
    {
        angular_z = 0.8;
        log_desc = "发送指令：左转 | 小车以0.8rad/s原地左转";
    }
    else if (cmd_text == "右转")
    {
        angular_z = -0.8;
        log_desc = "发送指令：右转 | 小车以0.8rad/s原地右转";
    }
    else if (cmd_text == "停止")
    {
        linear_x = 0.0;
        angular_z = 0.0;
        log_desc = "发送指令：停止 | 小车立即停止运动";
    }
    else
    {
       
        log_text_->append(QString("未知指令：%1 | 请输入：前进/后退/左转/右转/停止").arg(cmd_text));
        input_cmd_->clear();
        return;
    }

    // 发布速度指令
    publishCommand(linear_x, angular_z);
    // 显示日志
    log_text_->append(log_desc);
    // 清空输入框
    input_cmd_->clear();
}

void Qt_Ctrl::publishCommand(double linear_x, double angular_z)
{
    // 创建速度消息
    Twist msg;
    msg.linear.x = linear_x;
    msg.angular.z = angular_z;
    // 发布消息
    publisher_->publish(msg);
}