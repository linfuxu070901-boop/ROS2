import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node

def generate_launch_description():
  
    pkg_name = 'car_project'
    pkg_share = get_package_share_directory(pkg_name)

  
    urdf_path = os.path.join(pkg_share, 'urdf', 'my_car.urdf')
    with open(urdf_path, 'r') as f:
        robot_desc = f.read()

    # 启动Gazebo
    gazebo_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(get_package_share_directory('gazebo_ros'), 'launch', 'gazebo.launch.py')
        )
    )

    # 加载你的room房间模型到Gazebo
    spawn_room = Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=[
            '-entity', 'room',
            '-file', os.path.join(pkg_share, 'world', 'room', 'model.sdf'),
            '-x', '0', '-y', '0', '-z', '0'  # 房间世界原点
        ],
        output='screen'
    )

    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[{'robot_description': robot_desc}]
    )
  
    spawn_car = Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=[
            '-entity', 'my_car',
            '-topic', '/robot_description',
            '-x', '0', '-y', '0', '-z', '0.1'  
        ],
        output='screen'
    )

    return LaunchDescription([
        gazebo_launch,
        spawn_room,
        robot_state_publisher,
        spawn_car
    ])