import os
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_name = "car_project"
    # RViz配置
    rviz_config_path = os.path.join(
        get_package_share_directory(pkg_name),
        "rviz", "slam_config.rviz"
    )

   
    gmapping_node = Node(
        package="slam_gmapping",
        executable="slam_gmapping",
        name="slam_gmapping",
        output="screen",
        parameters=[
            {"base_frame": "base_link"},
            {"map_frame": "map"},
            {"odom_frame": "odom"},
            {"max_range": 10.0},
            {"maxUrange": 8.0},
            {"delta": 0.05},
            {"map_update_interval": 1.0}
        ],
        remappings=[
            ("/scan", "/scan")
        ]
    )

    # RViz地图
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="screen",
        arguments=["-d", rviz_config_path]
    )

    return LaunchDescription([
        gmapping_node,
        rviz_node
    ])