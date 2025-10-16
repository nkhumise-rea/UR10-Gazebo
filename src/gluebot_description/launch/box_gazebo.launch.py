from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable, IncludeLaunchDescription
from launch.substitutions import Command, LaunchConfiguration
import os
from pathlib import Path
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    gluebot_description_dir = get_package_share_directory("gluebot_description")
    
    # === create arguments ===
    model_arg = DeclareLaunchArgument( #robot_model
        name="model", 
        default_value=os.path.join(gluebot_description_dir,"urdf","ur_robot_gripper.xacro"), #w/ [gripper]
        description="Absolute path to the robot URDF file")
    
    grasp_box_arg = DeclareLaunchArgument( #grasp_box_model
        name="grasp_box_obj", 
        default_value=os.path.join(gluebot_description_dir,"urdf","grasp_box.urdf"), #w/ [gripper]
        description="Absolute path to the grasp_box URDF file")
    
    # === gazebo path setup ===
    gazebo_resource_path = SetEnvironmentVariable(
        name="GZ_SIM_RESOURCE_PATH",
        value=[str(Path(gluebot_description_dir).parent.resolve())])
    
    # === create descriptions ===
    #==== used_with_controllers ====#
    ros_distro = os.environ["ROS_DISTRO"]
    is_ignition = "True" if ros_distro == "humble" else "False"
    robot_description = ParameterValue(Command([
        "xacro ", LaunchConfiguration("model"),
        " is_ignition:=", is_ignition ]),
        value_type=str)
    
    grasp_box_description = ParameterValue(Command(["xacro ", LaunchConfiguration("grasp_box_obj")]), value_type=str)

    # === robot_state_publisher topics ===
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        parameters=[{"robot_description": robot_description,
                     "use_sim_time": True #running real_robot[False] or sim_robot[True]
                     }],
    )

    grasp_box_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="grasp_box_state_publisher",
        parameters=[{"robot_description": grasp_box_description,
                     "use_sim_time": True #running real_robot[False] or sim_robot[True]
                     }],
        remappings=[("/robot_description","/grasp_box_description")]
    )

    # === gazebo setup ===
    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            os.path.join(get_package_share_directory("ros_gz_sim"), "launch"), "/gz_sim.launch.py"]),
        launch_arguments=[("gz_args", [" -v 4 -r empty.sdf"])]
    )

    # === spawn entities in Gazebo ===
    gz_spawn_entity = Node(
        package="ros_gz_sim",
        executable="create",
        output="screen",
        arguments=[
            "-topic","robot_description",
            "-name","gluebot",
            # "-x","0.00",
            # "-y","0.00",
            # "-z","0.00",
            ]
    )

    grasp_box_gz_spawn_entity = Node(
        package="ros_gz_sim",
        executable="create",
        output="screen",
        arguments=[
            #"-topic","robot_description", #w/o remapping
            "-topic", "/grasp_box_description", #w/ remapping
            "-name","grasp_box",
            "-x","-0.75", #"0.34",
            "-y","0.13",
            "-z","0.10",
            ]
    )

    # === gazebo_ros2 ===
    gz_ros2_bridge = Node(
        package="ros_gz_bridge",
        executable="parameter_bridge",
        arguments=[
            "/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock", #remaps msgs gz -> ros2
            ]
    )

    return LaunchDescription([
        model_arg,
        grasp_box_arg,
        gazebo_resource_path,
        robot_state_publisher_node,
        grasp_box_state_publisher_node,
        gazebo,
        gz_spawn_entity,
        grasp_box_gz_spawn_entity,
        gz_ros2_bridge
    ])