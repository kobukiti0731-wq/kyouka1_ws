#!/usr/bin/env bash
set -e

source /opt/ros/humble/setup.bash
source ~/kyouka1_ws/install/setup.bash
source ~/kyouka1_ws/.venv/bin/activate
RUN_ID="${1:-run_001}"
EPISODES="${2:-}"
if [ -n "${EPISODES}" ]; then
  python3 ~/kyouka1_ws/src/rl/train_ppo.py --config ~/kyouka1_ws/src/rl/configs/ppo.yaml --run_id "${RUN_ID}" --episodes "${EPISODES}"
else
  python3 ~/kyouka1_ws/src/rl/train_ppo.py --config ~/kyouka1_ws/src/rl/configs/ppo.yaml --run_id "${RUN_ID}"
fi
