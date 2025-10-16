from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable, IncludeLaunchDescription
from launch.substitutions import Command, LaunchConfiguration
import os
import yaml
from pathlib import Path
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory
from moveit_configs_utils import MoveItConfigsBuilder
from moveit_configs_utils.launches import generate_moveit_rviz_launch

def generate_launch_description():
    gluebot_description_dir = get_package_share_directory("gluebot_description")
    model_arg = DeclareLaunchArgument(
        name="model", 
        default_value=os.path.join(gluebot_description_dir,"urdf","ur_robot_gripper.xacro"), #w/ [gripper]
        description="Absolute path to the robot URDF file")
    
    # world_arg = DeclareLaunchArgument(
    #     name="world", 
    #     # default_value=os.path.join(gluebot_description_dir,"worlds","default.sdf"), #w/ [gripper]
    #     default_value=os.path.join(gluebot_description_dir,"worlds","pickNplace.sdf"), #w/ [gripper] testing
    #     description="Absolute path to the test_world file")
    # world = LaunchConfiguration("world")

    gz_world_dir = os.path.join(gluebot_description_dir,"worlds","pickNplace.sdf")
    gz_arg = DeclareLaunchArgument(
        name="gz_args",
        # default_value="-v 4 -r empty.sdf --physics-engine gz-physics-bullet-featherstone-plugin", #empty_world
        default_value=f"-v 4 -r {gz_world_dir} --physics-engine gz-physics-bullet-featherstone-plugin",
        description="Gazebo arguments"
        )   
    
    gazebo_resource_path = SetEnvironmentVariable(
        name="GZ_SIM_RESOURCE_PATH",
        value=[str(Path(gluebot_description_dir).parent.resolve())])
    
    is_ignition = "True"
    robot_description = ParameterValue(Command([
        "xacro ", LaunchConfiguration("model"),
        " is_ignition:=", is_ignition ]),
        value_type=str)
                                       
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_description,
                     "use_sim_time": True #running real_robot[False] or sim_robot[True]
                     }])

    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            os.path.join(get_package_share_directory("ros_gz_sim"), "launch"), "/gz_sim.launch.py"]),
        # launch_arguments=[("gz_args", [" -v 4 -r empty.sdf"])]
        # launch_arguments=[("gz_args", [world, " -r"])]
        launch_arguments=[("gz_args", LaunchConfiguration("gz_args"))])

    gz_spawn_entity = Node(
        package="ros_gz_sim",
        executable="create",
        output="screen",
        arguments=[
            "-topic","robot_description",
            "-name","gluebot"
            ])


    config_path = os.path.join(gluebot_description_dir,"config","gazebo_bridge.yaml")
    with open(config_path, 'r') as f: #open gazebo_bridge.yaml
        config = yaml.safe_load(f)

    bridge_args = [] #create empty array  
    for entry in config['bridge']: #save contents of gazebo_bridge.yaml
        topic = entry['topic_name']
        ros_type = entry['ros_type']
        gz_type = entry['gz_type']
        bridge_args.append(f"{topic}@{ros_type}[{gz_type}") #specific format
    
    gz_ros2_bridge = Node(
        package="ros_gz_bridge",
        executable="parameter_bridge",
        arguments=bridge_args, #remaps msgs gz -> ros2
        output="screen")

    #=== controllers ===
    controller_manager = Node( #starts_control_manager
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[
            {"robot_description": robot_description},
            os.path.join(get_package_share_directory("gluebot_controller"),
                         "config",
                         "gluebot_controllers.yaml")
        ])

    joint_state_broadcaster_glue_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "joint_state_broadcaster_glue", #ros_param_name:gluebot_controllers.yaml
            "--controller-manager",
            "/controller_manager"
        ])

    robot_controller_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "robot_controller", #ros_param_name:gluebot_controllers.yaml
            "--controller-manager",
            "/controller_manager"
        ])

    gripper_controller_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "gripper_controller", #ros_param_name:gluebot_controllers.yaml
            "--controller-manager",
            "/controller_manager"
        ])

    #=== rviz ====
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="screen",
        arguments=["-d",os.path.join(gluebot_description_dir,"rviz","display.rviz")]
    )


    # moveit_config = MoveItConfigsBuilder("gluebot", package_name="my_moveit_config").to_moveit_configs()
    # move_group_node = Node(
    #     package="moveit_ros_move_group",
    #     executable="move_group",
    #     output="screen",
    #     parameters=[
    #         moveit_config.to_dict(),
    #         {"trajectory_execution.allowed_execution_duration_scaling": 2.0,},
    #         {"publish_robot_description_semantic": True},
    #         {"use_sim_time": True},
    #     ]
    # )

    # moveit_rviz_config = MoveItConfigsBuilder("robot", package_name="my_moveit_config").to_moveit_configs()
    # rviz_launch = generate_moveit_rviz_launch(moveit_rviz_config)

    return LaunchDescription([
        model_arg,
        # world_arg,
        gz_arg, 
        gazebo_resource_path,
        robot_state_publisher_node,
        gazebo,
        gz_spawn_entity,
        gz_ros2_bridge,
        controller_manager,
        joint_state_broadcaster_glue_spawner,
        robot_controller_spawner,
        gripper_controller_spawner,
        rviz_node
        # move_group_node,
        # *rviz_launch.entities
    ])