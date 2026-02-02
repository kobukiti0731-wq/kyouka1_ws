#!/usr/bin/env bash
set -euo pipefail
set +u

WORKDIR="/home/user/kyouka1_ws"
CONFIG_DEFAULT="$WORKDIR/src/kyouka1_nav_rl/config/env.yaml"

source /opt/ros/humble/setup.bash
if [ -f ~/turtlebot3_ws/install/setup.bash ]; then
  source ~/turtlebot3_ws/install/setup.bash
fi
source "$WORKDIR/install/setup.bash"
set -u

python3 "$WORKDIR/tools/check_env.py" \
  --config "${1:-$CONFIG_DEFAULT}"
