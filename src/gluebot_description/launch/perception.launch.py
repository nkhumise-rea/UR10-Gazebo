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

def generate_launch_description():
    gluebot_description_dir = get_package_share_directory("gluebot_description")
    
    # === create arguments ===
    model_arg = DeclareLaunchArgument(
        name="model", 
        default_value=os.path.join(gluebot_description_dir,"urdf","ur_robot_gripper.xacro"), #w/ [gripper]
        description="Absolute path to the robot URDF file")
        
    gz_world_dir = os.path.join(gluebot_description_dir,"worlds","platform_inspection.sdf") #pickNplace.sdf #twoObjectsDetection.sdf #blob_test.sdf
    gz_arg = DeclareLaunchArgument(
        name="gz_arguments",
        # default_value=f"{gz_world_dir} -r --physics-engine gz-physics-bullet-featherstone-plugin", 
        # default_value=f"{gz_world_dir} -r --physics-engine gz-physics-dartsim-plugin", 
        default_value=f"{gz_world_dir} -r ", 
        description="Gazebo arguments"
        )   
    
    # === gazebo path setup ===
    gazebo_resource_path = SetEnvironmentVariable(
        name="GZ_SIM_RESOURCE_PATH",
        value=[str(Path(gluebot_description_dir).parent.resolve())])
    
    # === create descriptions ===
    ros_distro = os.environ["ROS_DISTRO"]
    is_ignition = "True" if ros_distro == "humble" else "False"
    robot_description = ParameterValue(Command([
        "xacro ", LaunchConfiguration("model"),
        " is_ignition:=", is_ignition ]),
        value_type=str)

    # === robot_state_publisher topic ===                                     
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        parameters=[{"robot_description": robot_description,
                     "use_sim_time": True #running real_robot[False] or sim_robot[True]
                     }])
    
    # === gazebo open world ===
    world = LaunchConfiguration("world")
    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            os.path.join(get_package_share_directory("ros_gz_sim"), "launch"), "/gz_sim.launch.py"]),      
            launch_arguments=[("gz_args", LaunchConfiguration("gz_arguments"))])

    # === spawn robot in Gazebo ===
    gz_spawn_entity = Node(
        package="ros_gz_sim",
        executable="create",
        output="screen",
        arguments=[
            "-topic","robot_description",
            "-name","gluebot"
            ])

    # === bridge gazebo & ros2 topics ===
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
    
    # ==== pointcloud2_frame_remap ====
    pointcloud_frame_remap_node = Node( #remaps [wrist_3_link/camera] -> [camera_link]
        package="gluebot_executables",
        executable="pointcloud2_frame_remap.py",
        name='pointcloud2_frame_remap',
        output='screen',
        parameters=[{"use_sim_time": True}],
    )
    
    return LaunchDescription([
        SetEnvironmentVariable(name="GZ_DEBUG", value="true"),
        model_arg,
        gz_arg,
        gazebo_resource_path,
        robot_state_publisher_node,
        gazebo, #launchs_world
        gz_spawn_entity, #spawns_robot
        gz_ros2_bridge, #bridges topics gz_to_ros
        pointcloud_frame_remap_node, #
    ])
