# kyouka1_ws

`kyouka1_ws` is an RL navigation workspace targeting:
- Ubuntu 20.04 (Focal)
- ROS 2 Foxy
- Gazebo Classic 11

The repository now supports Foxy-oriented setup/build automation and avoids hard-coded Humble paths.

## One-command bootstrap (system setup + venv + build)

```bash
cd /path/to/kyouka1_ws
chmod +x tools/*.sh
./tools/bootstrap_ubuntu20_foxy.sh
```

Optional flags:
- `--skip-system`: skip apt/rosdep steps
- `--skip-venv`: skip Python venv setup
- `--with-lidar`: also run LiDAR hardware/SLAM setup (`tools/setup_lidar_foxy.sh`)
- Any other args are passed to `colcon build` (e.g. `--packages-select kyouka1_nav_rl`)

## Step-by-step

### 1) System setup (Ubuntu 20.04 + Foxy)

```bash
cd /path/to/kyouka1_ws
./tools/setup_ubuntu20_foxy.sh
```

This installs:
- ROS 2 Foxy desktop + Gazebo ROS packages
- TurtleBot3 Gazebo/description packages (optional at runtime but installed for compatibility)
- colcon/rosdep and build tools
- rosdep dependencies for this workspace

### 2) Build workspace

```bash
cd /path/to/kyouka1_ws
./tools/build_foxy.sh
```

### 3) Python venv (for RL scripts)

```bash
cd /path/to/kyouka1_ws
./tools/setup_venv.sh
```

### 4) LiDAR hardware + SLAM extras (real TurtleBot)

```bash
cd /path/to/kyouka1_ws
./tools/setup_lidar_foxy.sh
```

This configures:
- LiDAR drivers (`hls_lfcd_lds_driver`, `rplidar_ros`)
- SLAM packages (`slam_toolbox`, `cartographer`, `turtlebot3_cartographer`)
- udev rule `/dev/turtlebot_lidar`
- `dialout` permission setup for your Linux user

## Runtime

### Run Gazebo + environment node

```bash
./tools/run_sim.sh
```

By default, `run_sim.sh` requires the official TurtleBot3 Gazebo model. If you prefer the bundled minimal model:

```bash
KYOUKA1_ROBOT_SOURCE=bundled ./tools/run_sim.sh
```

### Train PPO

```bash
./tools/run_train.sh run_001
```

### Evaluate

```bash
source .venv/bin/activate
python3 src/rl/eval.py --config src/rl/configs/ppo.yaml --run_id run_001 --seed 0
```

### TensorBoard

```bash
source .venv/bin/activate
tensorboard --logdir outputs/runs
```

## TurtleBot3 LiDAR (real robot)

### Terminal 1: Bring up TurtleBot3 base + LiDAR (OpenCR + LDS)

```bash
./tools/run_tb3_robot.sh --model burger --usb-port /dev/ttyACM0
```

### Terminal 2: Verify LiDAR data

```bash
./tools/check_lidar.sh --topic /scan
```

### LiDAR-only mode (without full TurtleBot3 bringup)

```bash
./tools/run_lidar.sh --driver hlds --port /dev/turtlebot_lidar
# or
./tools/run_lidar.sh --driver rplidar --port /dev/turtlebot_lidar --baud 115200
```

## SLAM integration

### slam_toolbox (recommended)

Real robot:

```bash
./tools/run_slam.sh --backend slam_toolbox
```

Simulation (with `./tools/run_sim.sh` already running):

```bash
./tools/run_slam.sh --backend slam_toolbox --sim
```

### Cartographer

```bash
./tools/run_slam.sh --backend cartographer
```

### Save map

```bash
./tools/save_map.sh outputs/maps/my_map
```

## Notes

- Scripts default to `ROS_DISTRO=foxy`, but you can override via environment variables.
- Workspace path is auto-detected; hard-coded `/home/user/kyouka1_ws` is no longer required.
- Robot model loading falls back to bundled assets when `turtlebot3_gazebo` is unavailable.
- Gazebo API calls support both namespaced and non-namespaced service names.
