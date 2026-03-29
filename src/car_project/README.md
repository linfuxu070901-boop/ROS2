 # QT界面设计
1.功能描述：
        将用户输入的自定义消息转化为ros2可识别的控制指令或自定义话题消息
        显示记录用户发送的消息
2.使用模块：
        QlineEdit:接收用户输入的信息
        QPlusButton:发送按钮
        QTextBrowser:指令和反馈显示

当输入“前进”----/linear.x=1.0,angular.z=0.0/   
当输入“后退”----/linear.x=-1.0,angular.z=0.0/ 
当输入“左转”----/linear.x=0.2,angular.z=0.5/ 
当输入“右转”----/linear.x=0.2,angular.z=-0.5/ 
当输入“停止”----/linear.x=0.0,angular.z=0.0/
3.使用步骤：
        启动ROS2环境：“source install/setup.bash”
        运行qt节点;"ros2 run car_project qt_ctrl"
        在界面输入指令，点击发送，指令将被发送到/cmd_cel话题


# 小车操控模块
1.功能描述：
        订阅qt模块发送的指令并转化为控制gazebo小车运动的指令
2.运行方式；
        启动gazebo仿真环境“ros2 launch car_project car_gazebo.launch.py”     
        小车将会自动订阅/cmd_vel话题控制小车运动


# 激光雷达建图模块
1.功能描述：
        通过slam算法构建地图
2.slam启动流程：
        启动gazebo和小车“ros2 launch car_project car_gazebo.launch.py”
        启动slam“ros2 launch car_project slam_gmapping,launch.py”
        启动rviz“ros2 run rviz2 rviz2”
        操控小车建图

