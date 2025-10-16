import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import ExecuteProcess
from ament_index_python.packages import get_package_share_directory
from moveit_configs_utils import MoveItConfigsBuilder

def generate_launch_description():
    moveit_config = MoveItConfigsBuilder("gluebot", package_name="gluebot_moveit_config").to_moveit_configs()

    moveit_cpp_node = Node(
        name="approach_retreat_trajectory",
        package="my_moveit_scripts",
        executable="approach_retreat_trajectory",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.joint_limits,
            {"use_sim_time": True},
        ]
    )


    return LaunchDescription([
        moveit_cpp_node

    ])