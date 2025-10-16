from launch import LaunchDescription
from launch_ros.actions import Node
from moveit_configs_utils import MoveItConfigsBuilder

def generate_launch_description():
    moveit_config = MoveItConfigsBuilder("gluebot", package_name="gluebot_moveit_config").to_moveit_configs()

    moveit_cpp_node = Node(
        name="perception_pick_n_place",
        package="my_moveit_scripts",
        executable="perception_pick_n_place",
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