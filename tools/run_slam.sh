#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

BACKEND="${KYOUKA1_SLAM_BACKEND:-slam_toolbox}"
USE_SIM_TIME="${KYOUKA1_USE_SIM_TIME:-false}"
SIM_MODE=0
PARAMS_FILE=""
RESOLUTION="${KYOUKA1_CARTO_RESOLUTION:-0.05}"
PUBLISH_PERIOD_SEC="${KYOUKA1_CARTO_PUBLISH_PERIOD:-1.0}"

usage() {
  cat <<'USAGE'
Usage: tools/run_slam.sh [options]

Options:
  --backend <slam_toolbox|cartographer>  SLAM backend (default: slam_toolbox)
  --sim                                  Use simulation defaults (use_sim_time=true)
  --use-sim-time <true|false>            Set use_sim_time explicitly
  --params <yaml>                        slam_toolbox params file
  --resolution <float>                   cartographer occupancy grid resolution
  --publish-period-sec <float>           cartographer occupancy grid period
  -h, --help                             Show this help
USAGE
}

while [ $# -gt 0 ]; do
  case "$1" in
    --backend)
      shift
      BACKEND="$1"
      ;;
    --sim)
      SIM_MODE=1
      USE_SIM_TIME=true
      ;;
    --use-sim-time)
      shift
      USE_SIM_TIME="$1"
      ;;
    --params)
      shift
      PARAMS_FILE="$1"
      ;;
    --resolution)
      shift
      RESOLUTION="$1"
      ;;
    --publish-period-sec)
      shift
      PUBLISH_PERIOD_SEC="$1"
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      echo "Unknown option: $1" >&2
      usage >&2
      exit 1
      ;;
  esac
  shift
done

case "$BACKEND" in
  slam_toolbox|cartographer)
    ;;
  *)
    echo "Unsupported --backend value: ${BACKEND}" >&2
    exit 1
    ;;
esac

sanitize_python_env() {
  unset PYTHONHOME PYTHONPATH
  unset CONDA_PREFIX CONDA_DEFAULT_ENV CONDA_EXE CONDA_PYTHON_EXE CONDA_SHLVL
  unset _CE_CONDA _CE_M

  local cleaned="" p
  local old_ifs="$IFS"
  IFS=':'
  for p in $PATH; do
    case "$p" in
      *anaconda*|*miniconda*|*conda*)
        continue
        ;;
    esac
    if [ -z "$cleaned" ]; then
      cleaned="$p"
    else
      cleaned="$cleaned:$p"
    fi
  done
  IFS="$old_ifs"
  PATH="$cleaned"
  export PATH
}

if [ ! -f "/opt/ros/${ROS_DISTRO}/setup.bash" ]; then
  echo "ROS setup not found: /opt/ros/${ROS_DISTRO}/setup.bash" >&2
  exit 1
fi

sanitize_python_env
export PATH="/usr/bin:/bin:${PATH}"

set +u
source "/opt/ros/${ROS_DISTRO}/setup.bash"
if [ -f "${INSTALL_DIR}/setup.bash" ]; then
  source "${INSTALL_DIR}/setup.bash"
fi
set -u

export PATH="/opt/ros/${ROS_DISTRO}/bin:/usr/bin:/bin:${PATH}"
export PYTHONNOUSERSITE=1

if [ "$BACKEND" = "slam_toolbox" ]; then
  if ! ros2 pkg prefix slam_toolbox >/dev/null 2>&1; then
    echo "Package not found: slam_toolbox" >&2
    echo "Install with: ./tools/setup_lidar_foxy.sh" >&2
    exit 1
  fi

  if [ -z "$PARAMS_FILE" ]; then
    if [ "$SIM_MODE" -eq 1 ]; then
      PARAMS_FILE="${ROOT}/tools/config/slam_toolbox_tb3_sim.yaml"
    else
      PARAMS_FILE="${ROOT}/tools/config/slam_toolbox_tb3_real.yaml"
    fi
  fi

  if [ ! -f "$PARAMS_FILE" ]; then
    echo "SLAM params file not found: ${PARAMS_FILE}" >&2
    exit 1
  fi

  echo "[run_slam] backend=slam_toolbox use_sim_time=${USE_SIM_TIME} params=${PARAMS_FILE}"
  exec ros2 launch slam_toolbox online_async_launch.py \
    use_sim_time:="${USE_SIM_TIME}" \
    params_file:="${PARAMS_FILE}"
fi

if ! ros2 pkg prefix turtlebot3_cartographer >/dev/null 2>&1; then
  echo "Package not found: turtlebot3_cartographer" >&2
  echo "Install with: ./tools/setup_lidar_foxy.sh" >&2
  exit 1
fi

export TURTLEBOT3_MODEL="${TURTLEBOT3_MODEL:-burger}"
echo "[run_slam] backend=cartographer use_sim_time=${USE_SIM_TIME} model=${TURTLEBOT3_MODEL}"
exec ros2 launch turtlebot3_cartographer cartographer.launch.py \
  use_sim_time:="${USE_SIM_TIME}" \
  resolution:="${RESOLUTION}" \
  publish_period_sec:="${PUBLISH_PERIOD_SEC}"
