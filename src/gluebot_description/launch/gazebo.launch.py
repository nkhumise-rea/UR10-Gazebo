from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable, IncludeLaunchDescription
from launch.substitutions import Command, LaunchConfiguration, PathJoinSubstitution
import os
from pathlib import Path
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    gluebot_description_dir = get_package_share_directory("gluebot_description")

    # testing_dir = get_package_share_directory("gluebot_description") / 'urdf' / 'ur_arm.urdf.xacro'

    model_arg = DeclareLaunchArgument(
        name="model", 
        # default_value=os.path.join(gluebot_description_dir,"urdf","ur_arm.urdf.xacro"), #w/o [gripper]
        default_value=os.path.join(gluebot_description_dir,"urdf","ur_robot_gripper.xacro"), #w/ [gripper]
        description="Absolute path to the robot URDF file"
        )

    gz_arg = DeclareLaunchArgument(
        name="gz_args",
        # default_value="-v 4 -r empty.sdf --physics-engine gz-physics-bullet-featherstone-plugin",
        default_value="-v 4 -r empty.sdf --physics-engine gz-physics-dartsim-plugin",
        description="Gazebo arguments"
        )    

    gazebo_resource_path = SetEnvironmentVariable(
        name="GZ_SIM_RESOURCE_PATH",
        value=[str(Path(gluebot_description_dir).parent.resolve())])
    
    #==== used_without_controllers ====#
    # robot_description = ParameterValue(Command(["xacro ",LaunchConfiguration("model")]),value_type=str)
    # robot_description = ParameterValue(Command(['xacro ', str(testing_dir) ]), value_type=str)
   
    # """
    #==== used_with_controllers ====#
    ros_distro = os.environ["ROS_DISTRO"]
    is_ignition = "True" if ros_distro == "humble" else "False"
    physics_engine = "" if ros_distro == "humble" else "--physics-engine gz-physics-bullet-featherstonre-plugin"
    robot_description = ParameterValue(Command([
        "xacro ", LaunchConfiguration("model"),
        " is_ignition:=", is_ignition ]),
        value_type=str)
    # ""
                                       
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_description,
                     "use_sim_time": True #running real_robot[False] or sim_robot[True]
                     }],
    )

    joint_state_publisher_node = Node(
            package='joint_state_publisher',
            executable='joint_state_publisher',
            name='joint_state_publisher',
            output='screen'
    )

    urdf_xxx = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            os.path.join(get_package_share_directory("urdf_launch"), "launch","description.launch.py") ]), #"display.launch.py"
        launch_arguments={
            "urdf_package" : "gluebot_description",
            "urdf_package_path" : PathJoinSubstitution(["urdf","ur_arm.urdf.xacro"])
        }.items()
    )

    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            os.path.join(get_package_share_directory("ros_gz_sim"), "launch"), "/gz_sim.launch.py"]),
        # launch_arguments=[("gz_args", [" -v 4 -r empty.sdf "])]
        launch_arguments=[("gz_args", LaunchConfiguration("gz_args"))]
        
    )

    gz_spawn_entity = Node(
        package="ros_gz_sim",
        executable="create",
        output="screen",
        arguments=[
            "-topic","robot_description",
            "-name","gluebot"
            ]
    )

    gz_ros2_bridge = Node(
        package="ros_gz_bridge",
        executable="parameter_bridge",
        arguments=[
            "/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock", #remaps msgs gz -> ros2
            ]
    )

    return LaunchDescription([
        model_arg,
        gz_arg,
        gazebo_resource_path,
        robot_state_publisher_node,
        joint_state_publisher_node,
        # urdf_xxx,
        gazebo,
        gz_spawn_entity,
        gz_ros2_bridge
    ])