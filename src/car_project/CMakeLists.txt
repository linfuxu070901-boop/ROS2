cmake_minimum_required(VERSION 3.8)
project(car_project)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#  Qt配置
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(gazebo_ros REQUIRED)
find_package(Qt5 REQUIRED COMPONENTS Core Widgets)


include_directories(
  include
  include/car_project
  ${Qt5Core_INCLUDE_DIRS}
  ${Qt5Widgets_INCLUDE_DIRS}
)

# Qt控制界面
add_executable(qt_ctrl
  src/main.cpp
  src/qt_ctrl.cpp
  qt_ctrl.hpp
)


ament_target_dependencies(qt_ctrl
  rclcpp
  geometry_msgs
  std_msgs
  gazebo_ros
)


target_link_libraries(qt_ctrl
  Qt5::Core
  Qt5::Widgets
)


add_executable(cmd_subscriber
  src/cmd_subscriber.cpp
)

ament_target_dependencies(cmd_subscriber
  rclcpp
  geometry_msgs
)

install(TARGETS
  qt_ctrl
  cmd_subscriber
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY urdf launch rviz maps world
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()