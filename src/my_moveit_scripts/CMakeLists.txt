cmake_minimum_required(VERSION 3.8)
project(my_moveit_scripts)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(moveit_core REQUIRED)
find_package(moveit_ros_planning REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(interactive_markers REQUIRED)
find_package(geometric_shapes REQUIRED)
find_package(control_msgs REQUIRED)
find_package(moveit_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(grasping_msgs REQUIRED)

#gazebo_stuff
find_package(gz-transport14 REQUIRED)

# find_package(Protobuf REQUIRED)
# add_executable(attach_cmd src/attach_cmd.cpp)
# target_link_libraries(attach_cmd gz-transport::gz-transport protobuf::libprotobuf)
# target_compile_features(attach_cmd PRIVATE cxx_std_17)

add_executable(joint_space_trajectory
  src/joint_space_trajectory.cpp)
target_include_directories(joint_space_trajectory
PUBLIC include)
target_link_libraries(joint_space_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(joint_space_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(goal_pose_trajectory
  src/goal_pose_trajectory.cpp)
target_include_directories(goal_pose_trajectory
PUBLIC include)
target_link_libraries(goal_pose_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(goal_pose_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(double_motion_trajectory
  src/double_motion_trajectory.cpp)
target_include_directories(double_motion_trajectory
PUBLIC include)
target_link_libraries(double_motion_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(double_motion_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(gripper_control
  src/gripper_control.cpp)
target_include_directories(gripper_control
PUBLIC include)
target_link_libraries(gripper_control PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(gripper_control
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(approach_retreat_trajectory
  src/approach_retreat_trajectory.cpp)
target_include_directories(approach_retreat_trajectory
PUBLIC include)
target_link_libraries(approach_retreat_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(approach_retreat_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(cartesian_trajectory
  src/cartesian_trajectory.cpp)
target_include_directories(cartesian_trajectory
PUBLIC include)
target_link_libraries(cartesian_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(cartesian_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(draw_x_cartesian_trajectory
  src/draw_x_cartesian_trajectory.cpp)
target_include_directories(draw_x_cartesian_trajectory
PUBLIC include)
target_link_libraries(draw_x_cartesian_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(draw_x_cartesian_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)


add_executable(kinematics_plugin_trajectory
  src/kinematics_plugin_trajectory.cpp)
target_include_directories(kinematics_plugin_trajectory
PUBLIC include)
target_link_libraries(kinematics_plugin_trajectory PUBLIC
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(kinematics_plugin_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)

add_executable(pick_n_place_trajectory
  src/pick_n_place_trajectory.cpp)
target_include_directories(pick_n_place_trajectory
PUBLIC include)
target_link_libraries(pick_n_place_trajectory 
  ${control_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(pick_n_place_trajectory
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs)
### testing
target_include_directories(pick_n_place_trajectory
  PUBLIC include
    ${gz-transport14_INCLUDE_DIRS})

target_link_libraries(pick_n_place_trajectory
    gz-transport14::gz-transport14)
### testing

  
add_executable(perception_pick_n_place
  src/perception_pick_n_place.cpp)
# target_include_directories(perception_pick_n_place
# PUBLIC include)
target_link_libraries(perception_pick_n_place 
  ${control_msgs_TARGETS}
  ${grasping_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(perception_pick_n_place
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs
#   grasping_msgs)

### testing
target_include_directories(perception_pick_n_place
  PUBLIC include
    ${gz-transport14_INCLUDE_DIRS})

target_link_libraries(perception_pick_n_place
    gz-transport14::gz-transport14)
### testing

add_executable(moveit_follow_target
  src/moveit_follow_target.cpp)
target_include_directories(moveit_follow_target
PUBLIC include)
target_link_libraries(moveit_follow_target PUBLIC
  ${control_msgs_TARGETS}
  ${geometry_msgs_TARGETS}
  interactive_markers::interactive_markers
  moveit_core::moveit_collision_detection
  moveit_core::moveit_collision_detection_bullet
  moveit_core::moveit_collision_detection_fcl
  moveit_core::moveit_collision_distance_field
  moveit_core::moveit_constraint_samplers
  moveit_core::moveit_distance_field
  moveit_core::moveit_dynamics_solver
  moveit_core::moveit_exceptions
  moveit_core::moveit_kinematic_constraints
  moveit_core::moveit_kinematics_base
  moveit_core::moveit_kinematics_metrics
  moveit_core::moveit_macros
  moveit_core::moveit_planning_interface
  moveit_core::moveit_planning_scene
  moveit_core::moveit_robot_model
  moveit_core::moveit_robot_state
  moveit_core::moveit_robot_trajectory
  moveit_core::moveit_smoothing_base
  moveit_core::moveit_test_utils
  moveit_core::moveit_trajectory_processing
  moveit_core::moveit_transforms
  moveit_core::moveit_utils
  moveit_ros_planning::default_request_adapter_parameters
  moveit_ros_planning::default_response_adapter_parameters
  moveit_ros_planning::kinematics_parameters
  moveit_ros_planning::moveit_collision_plugin_loader
  moveit_ros_planning::moveit_constraint_sampler_manager_loader
  moveit_ros_planning::moveit_cpp
  moveit_ros_planning::moveit_kinematics_plugin_loader
  moveit_ros_planning::moveit_plan_execution
  moveit_ros_planning::moveit_planning_pipeline
  moveit_ros_planning::moveit_planning_pipeline_interfaces
  moveit_ros_planning::moveit_planning_scene_monitor
  moveit_ros_planning::moveit_rdf_loader
  moveit_ros_planning::moveit_robot_model_loader
  moveit_ros_planning::moveit_trajectory_execution_manager
  moveit_ros_planning::planning_pipeline_parameters
  moveit_ros_planning::srdf_publisher_node
  moveit_ros_planning_interface::moveit_common_planning_interface_objects
  moveit_ros_planning_interface::moveit_move_group_interface
  moveit_ros_planning_interface::moveit_planning_scene_interface
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
)
# ament_target_dependencies(moveit_follow_target
#   ament_cmake
#   rclcpp
#   rclcpp_action
#   moveit_core
#   moveit_ros_planning_interface
#   interactive_markers
#   moveit_ros_planning
#   control_msgs
#   geometry_msgs)

install(TARGETS
  joint_space_trajectory
  goal_pose_trajectory
  double_motion_trajectory
  gripper_control
  approach_retreat_trajectory
  cartesian_trajectory
  draw_x_cartesian_trajectory
  kinematics_plugin_trajectory
  pick_n_place_trajectory
  moveit_follow_target
  perception_pick_n_place
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY 
  launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
