cmake_minimum_required(VERSION 3.8)
project(gluebot_executables)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclpy REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(gz-transport14 REQUIRED)
find_package(gz-msgs11 REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(OpenCV REQUIRED)
find_package(cv_bridge REQUIRED)

add_executable(simple_moveit_interface 
  src/simple_moveit_interface.cpp)
target_link_libraries(simple_moveit_interface PUBLIC
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp)
# ament_target_dependencies(simple_moveit_interface
#   ament_cmake
#   rclcpp 
#   moveit_ros_planning_interface)

add_executable(pose_bridge_node 
  src/pose_bridge_node.cpp)
target_link_libraries(pose_bridge_node 
  ${geometry_msgs_TARGETS}
  rclcpp::rclcpp)
# ament_target_dependencies(pose_bridge_node 
#   ament_cmake
#   rclcpp 
#   geometry_msgs)

target_link_libraries(pose_bridge_node
  gz-transport14::gz-transport14
  gz-msgs11::gz-msgs11)

install(TARGETS
  simple_moveit_interface
  pose_bridge_node
  DESTINATION lib/${PROJECT_NAME})

install(PROGRAMS
  gluebot_executables/pointcloud2_frame_remap.py
  gluebot_executables/object_detection.py
  DESTINATION lib/${PROJECT_NAME})



ament_package()
