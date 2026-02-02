#!/usr/bin/env bash
set -e

source /opt/ros/humble/setup.bash
if [ -f ~/turtlebot3_ws/install/setup.bash ]; then
  source ~/turtlebot3_ws/install/setup.bash
fi
source ~/kyouka1_ws/install/setup.bash
export TURTLEBOT3_MODEL=burger
ros2 launch kyouka1_nav_rl sim.launch.py
