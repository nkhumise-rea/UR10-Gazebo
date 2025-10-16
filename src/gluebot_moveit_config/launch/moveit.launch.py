from moveit_configs_utils import MoveItConfigsBuilder
from moveit_configs_utils.launches import generate_move_group_launch
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    gluebot_description_dir = get_package_share_directory("gluebot_description")
    
    
    
    
    
    moveit_config = (
        MoveItConfigsBuilder(
            "gluebot", 
            package_name="gluebot_moveit_config"
        ).robot_description(
            file_path=os.path.join(gluebot_description_dir,"urdf","ur_robot_gripper.xacro"), #w/ [gripper]    
        ).robot_description_semantic(
            file_path="config/robot.srdf"
        ).trajectory_execution(
            file_path="config/moveit_controllers.yaml"
        ).to_moveit_configs())
        
    move_group_node = Node(
        package="moveit_ros_move_group",
        executable="move_group",
        output="screen",
        parameters=[
            moveit_config.to_dict(),
            moveit_config.joint_limits,
            # {"trajectory_execution.allowed_execution_duration_scaling": 2.0,},
            {"publish_robot_description_semantic": True},
            {"use_sim_time": True}],
        arguments=["--ros-args", "--log-level","info"])
    
    rviz_config = os.path.join(get_package_share_directory("gluebot_moveit_config"),"config","moveit.rviz") 
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="screen",
        arguments=["-d",rviz_config],
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.joint_limits]
    )

    # return generate_move_group_launch(moveit_config)
    return LaunchDescription([
        move_group_node,
        rviz_node
    ])