from launch import LaunchDescription
from launch_ros.actions import Node
from moveit_configs_utils import MoveItConfigsBuilder

from ament_index_python.packages import get_package_share_directory
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, TimerAction, RegisterEventHandler, OpaqueFunction
import os
from launch.substitutions import LaunchConfiguration
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.event_handlers import OnProcessStart

def generate_launch_description():
    
    #=== Get package locations  ===
    description_dir = get_package_share_directory("gluebot_description")
    controller_dir = get_package_share_directory("gluebot_controller")
    moveit_config_dir = get_package_share_directory("gluebot_moveit_config")

    #=== Declare arguments ===
    gazebo_arg = DeclareLaunchArgument(
        name="pick_gazebo", 
        default_value=os.path.join(description_dir,"launch","pick_gazebo.launch.py"), 
        description="Absolute path to -> pick_gazebo.launch.py <- file")
    
    controller_arg = DeclareLaunchArgument(
        name="controller", 
        default_value=os.path.join(controller_dir,"launch","controller.launch.py"), 
        description="Absolute path to -> controller.launch.py <- file")

    moveit_group_arg = DeclareLaunchArgument(
        name="move_group", 
        default_value=os.path.join(moveit_config_dir,"launch","move_group.launch.py"), 
        description="Absolute path to -> move_group.launch.py <- file")

    moveit_rviz_arg = DeclareLaunchArgument(
        name="moveit_rviz", 
        default_value=os.path.join(moveit_config_dir,"launch","moveit_rviz.launch.py"), 
        description="Absolute path to -> moveit_rviz.launch.py <- file")

    #=== Assign variables ===
    pick_gazebo = LaunchConfiguration("pick_gazebo")
    controller = LaunchConfiguration("controller")
    move_group = LaunchConfiguration("move_group")
    moveit_rviz = LaunchConfiguration("moveit_rviz")

    #=== Launch the Launch files ===
    launch_pick_gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([pick_gazebo]))

    launch_controller = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([controller]))

    launch_move_group = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([move_group]))

    launch_moveit_rviz = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([moveit_rviz]))

    #=== control launching time sequence [method_1 - good for nodes]===
    # start_launch_controller = RegisterEventHandler( #launch controller after 2s of launching pick_gazebo
    #     OnProcessStart(
    #         target_action=launch_pick_gazebo,
    #         on_start=[
    #             TimerAction(
    #                 period=2.0, #2s delay
    #                 actions=[launch_controller])]))

    # start_launch_move_group = RegisterEventHandler( #launch move_group after 2s of launching controller
    #     OnProcessStart(
    #         target_action=launch_controller,
    #         on_start=[
    #             TimerAction(
    #                 period=2.0, #2s delay
    #                 actions=[launch_move_group])]))

    # start_launch_moveit_rviz = RegisterEventHandler( #launch moveit_rviz after 2s of launching move_group
    #     OnProcessStart(
    #         target_action=launch_move_group,
    #         on_start=[
    #             TimerAction(
    #                 period=2.0, #2s delay
    #                 actions=[launch_moveit_rviz])]))

    #=== control launching time sequence [method_2 - good for launch files]===
    launch_files = [launch_pick_gazebo,
                    launch_controller,
                    launch_move_group,
                    launch_moveit_rviz]

    #=== start node ===
    moveit_config = MoveItConfigsBuilder("gluebot", package_name="gluebot_moveit_config").to_moveit_configs()
    moveit_cpp_node = Node(
        name="moveit_follow_target",
        package="my_moveit_scripts",
        executable="moveit_follow_target",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.joint_limits,
            {"use_sim_time": True},
        ]
    )

    pose_bridge_node = Node(
        name="pose_bridge_node",
        package="gluebot_executables",
        executable="pose_bridge_node",
    )

    return LaunchDescription([
        gazebo_arg ,
        controller_arg,
        moveit_group_arg,
        moveit_rviz_arg,

        #--- using method_1 ---
        # launch_pick_gazebo,
        # start_launch_controller,
        # start_launch_move_group,
        # start_launch_moveit_rviz,
        
        #--- using method_2 ---
        OpaqueFunction(function=lambda context: launch_in_order(context, launch_files)), #executes functions
        moveit_cpp_node,
        TimerAction(period=4.0,actions=[pose_bridge_node])
    ])

#Function to run launch actions sequentially
def launch_in_order(context, launch_files):
    sequence = []
    delay = 0.0
    for action in launch_files:
        sequence.append(
            TimerAction(
                period=delay,
                actions=[action]
            )
        )
        delay += 4.0 #2s delay
    return sequence
