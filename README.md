# kyouka1_ws

ROS2 Humble + Gazebo Classic 11 RL environment for TurtleBot3 Burger-like robot.

## Prerequisites
- ROS2 Humble installed in `/opt/ros/humble`
- Gazebo Classic 11 + gazebo_ros_pkgs
- (Optional) TurtleBot3 Gazebo assets

If TurtleBot3/Gazebo packages are missing, install:
```
sudo apt update
sudo apt install -y ros-humble-gazebo-ros-pkgs ros-humble-gazebo-ros
sudo apt install -y ros-humble-turtlebot3-gazebo ros-humble-turtlebot3-description
```

## Build
```
cd ~/kyouka1_ws
source /opt/ros/humble/setup.bash
colcon build --symlink-install
```

## Setup Python venv
```
cd ~/kyouka1_ws
./tools/setup_venv.sh
```

## Run Gazebo + Env
```
./tools/run_sim.sh
```

## Train PPO
```
./tools/run_train.sh
```

## TensorBoard
```
source ~/kyouka1_ws/.venv/bin/activate
tensorboard --logdir ~/kyouka1_ws/src/rl/logs
```

## Troubleshooting
- **`/scan` not publishing**: Ensure Gazebo is running and the robot model spawned. Check `ros2 topic list` for `/scan`.
- **`/cmd_vel` has no effect**: Verify the diff_drive plugin in `models/turtlebot3_burger/model.sdf` and ensure Gazebo Classic is used.
- **Gazebo services missing**: Check `/gazebo/spawn_entity` and `/gazebo/set_model_state` with `ros2 service list`. If only `/gazebo/spawn_sdf_model` exists, it is supported automatically.

## Notes
- The environment uses a minimal TurtleBot3 Burger-like SDF model bundled in this repo. If you have `turtlebot3_gazebo` installed, you can switch to those assets by editing `launch/sim.launch.py`.
- Services:
  - `/kyouka1_env/reset_episode`
  - `/kyouka1_env/get_observation`
  - `/kyouka1_env/get_status`
# disable1
# PPO1
# PPO1
