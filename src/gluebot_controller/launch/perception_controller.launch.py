from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.actions import DeclareLaunchArgument, TimerAction
from launch.substitutions import Command, LaunchConfiguration
import os
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():

    robot_description = ParameterValue(
        Command([
                "xacro ",
                #os.path.join(get_package_share_directory("gluebot_description"),"urdf","ur_arm.xacro") #w/o [gripper]
                os.path.join(get_package_share_directory("gluebot_description"),"urdf","ur_robot_gripper.xacro"), #w/ [gripper]
            ]),
        value_type=str)

    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        output="both",
        parameters=[{"robot_description": robot_description}],
    )

    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2_test",
        output="screen",
        # arguments=["-d",os.path.join(get_package_share_directory("gluebot_description"),"rviz","display.rviz")]
        # arguments=["-d",os.path.join(get_package_share_directory("gluebot_controller"),"rviz","rvig_config.rviz")]
        arguments=["-d",os.path.join(get_package_share_directory("gluebot_controller"),"rviz","perception.rviz")]
    
    )

    robot_controllers = os.path.join(get_package_share_directory("gluebot_controller"),"config","gluebot_controllers.yaml")
    controller_manager = Node( #starts_control_manager
        package="controller_manager",
        executable="ros2_control_node",
        # parameters=[robot_controllers], 
        parameters=[
            {"robot_description": robot_description}, 
            robot_controllers],
        output="both" 
    )

    joint_state_broadcaster_glue_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "joint_state_broadcaster_glue", #ros_param_name:gluebot_controllers.yaml
        ],
        # parameters=[{'rate': 50.0}] #testing <-
    )

    robot_controller_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "robot_controller", #ros_param_name:gluebot_controllers.yaml
            "--param-file", robot_controllers #testing
        ],
    )

    gripper_controller_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "gripper_controller", #ros_param_name:gluebot_controllers.yaml
            "--param-file", robot_controllers #testing
        ],
    )


    # ros2 run simple_grasping basic_grasping_perception_node
    perception_node = Node(
        package="simple_grasping",
        executable="basic_grasping_perception_node",
    )

    moveit_config_dir = get_package_share_directory("gluebot_moveit_config")
    moveit_group_arg = DeclareLaunchArgument(
        name="move_group", 
        default_value=os.path.join(moveit_config_dir,"launch","move_group.launch.py"), 
        description="Absolute path to -> move_group.launch.py <- file")

    # ==== pointcloud2_frame_remap ====
    pointcloud_frame_remap_node = Node( #remaps [wrist_3_link/camera] -> [camera_link]
        package="gluebot_executables",
        executable="pointcloud2_frame_remap.py",
        name='pointcloud2_frame_remap',
        output='screen',
        parameters=[{"use_sim_time": True}],
    )

    return LaunchDescription([
            robot_state_publisher_node, 
            controller_manager, 
            robot_controller_spawner,
            gripper_controller_spawner,
            joint_state_broadcaster_glue_spawner,
            perception_node,
            # pointcloud_frame_remap_node,
            TimerAction(period=8.0,actions=[rviz_node]),
            # pointcloud_frame_remap_node,
            # TimerAction(period=5.0,actions=[pointcloud_frame_remap_node]),
            # TimerAction(period=5.0,actions=[moveit_group_arg]),
            # TimerAction(period=5.0,actions=[rviz_node])
            # moveit_group_arg,
            # rviz_node,
    ])

    # return LaunchDescription([
    #         joint_state_publisher_node,
    #         robot_state_publisher_node,

    #         # Delay controller_manager until robot_description is available
    #         TimerAction(period=2.0, actions=[controller_manager]),

    #         # Delay spawners slightly after controller_manager
    #         TimerAction(period=3.0, actions=[robot_controller_spawner]),
    #         TimerAction(period=3.0, actions=[gripper_controller_spawner]),
    #         TimerAction(period=3.0, actions=[joint_state_broadcaster_glue_spawner]),

    #         TimerAction(period=4.0, actions=[rviz_node])
    # ])
