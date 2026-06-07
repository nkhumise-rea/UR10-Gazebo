# UR10-Gazebo

A ROS 2 + Gazebo simulation of a Universal Robots UR arm equipped with a custom gripper ("gluebot"), built for research into perception-driven pick-and-place and grasping. The workspace integrates robot description, MoveIt 2 motion planning, depth-camera perception, grasp detection, and custom Gazebo physics plugins.

## Features

- **Robot description** — URDF/Xacro models of a UR arm, custom grippers, and a depth camera, with launch files for both RViz visualisation and Gazebo (`gz-sim`) simulation.
- **MoveIt 2 motion planning** — full MoveIt configuration plus a library of example trajectories (joint-space, Cartesian, approach/retreat, pick-and-place).
- **Perception** — RGB-D object-detection nodes (OpenCV / `cv_bridge`) and point-cloud frame remapping for grasp planning.
- **Grasping** — grasp-pose detection via `simple_grasping`, exposed through a ROS 2 action interface.
- **Custom Gazebo plugins** — a `grasp_fix_plugin` for reliable attach/detach during grasping, and a `squeeze_film` system plugin modelling squeeze-film effects between contacting surfaces.
- **RL agent** — a package scaffold for reinforcement-learning-based control of the manipulation task.

## Workspace layout

| Package | Description |
|---|---|
| `gluebot_description` | URDF/Xacro robot, gripper, and camera models; Gazebo & RViz launch files |
| `gluebot_moveit_config` | MoveIt 2 configuration (controllers, kinematics, planning) |
| `gluebot_moveit` | MoveIt bring-up launch files |
| `gluebot_controller` | `ros2_control` controller configuration |
| `gluebot_msg` | Custom message/interface definitions |
| `gluebot_executables` | Perception nodes (object detection, point-cloud frame remap) |
| `my_moveit_scripts` | Example MoveIt motion programs and their launch files |
| `get_object_pose_action_client` | Action client for querying detected object poses |
| `object_detection` | Perception assets |
| `simple_grasping` | Grasp-perception components (ROS 2 port, M. Ferguson) |
| `grasp_fix_plugin` | Gazebo plugin to rigidly attach a grasped object to the gripper |
| `squeeze_film` | Custom Gazebo `gz-sim` system plugin (squeeze-film dynamics) |
| `rl_agent` | Reinforcement-learning agent package |

## Requirements

- ROS 2 (Humble or later)
- The new Gazebo (`gz-sim`) with `ros_gz_sim` / `ros_gz_bridge`
- MoveIt 2
- `colcon`, `rosdep`
- OpenCV and `cv_bridge` (for perception nodes)

## Build

```bash
# from the workspace root (UR10-Gazebo/)
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

## Usage

Launch the robot in Gazebo:

```bash
ros2 launch gluebot_description gazebo.launch.py
```

Bring up MoveIt 2:

```bash
ros2 launch gluebot_moveit_config moveit.launch.py
```

Run an example pick-and-place trajectory:

```bash
ros2 launch my_moveit_scripts perception_pick_n_place.launch.py
```

Start the object-detection node:

```bash
ros2 run gluebot_executables object_detection
```

> Package names and launch files map directly to the table above — explore `src/<package>/launch/` for the full set of available demos.

## Notes

The `simple_grasping` package is a ROS 2 port of the original work by Michael Ferguson and retains its upstream licence.
