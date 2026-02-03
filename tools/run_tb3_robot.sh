#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

TURTLEBOT3_MODEL="${TURTLEBOT3_MODEL:-burger}"
USB_PORT="${KYOUKA1_OPENCR_PORT:-/dev/ttyACM0}"
USE_SIM_TIME="${KYOUKA1_USE_SIM_TIME:-false}"

usage() {
  cat <<'USAGE'
Usage: tools/run_tb3_robot.sh [options]

Options:
  --model <burger|waffle|waffle_pi>  TurtleBot3 model (default: burger)
  --usb-port <device>                OpenCR serial port (default: /dev/ttyACM0)
  --use-sim-time <true|false>        use_sim_time (default: false)
  -h, --help                         Show this help
USAGE
}

while [ $# -gt 0 ]; do
  case "$1" in
    --model)
      shift
      TURTLEBOT3_MODEL="$1"
      ;;
    --usb-port)
      shift
      USB_PORT="$1"
      ;;
    --use-sim-time)
      shift
      USE_SIM_TIME="$1"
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

if ! ros2 pkg prefix turtlebot3_bringup >/dev/null 2>&1; then
  echo "Package not found: turtlebot3_bringup" >&2
  echo "Install with: ./tools/setup_lidar_foxy.sh" >&2
  exit 1
fi

if [ ! -e "$USB_PORT" ]; then
  echo "OpenCR serial port not found: ${USB_PORT}" >&2
  exit 1
fi

if [ ! -e /dev/ttyUSB0 ]; then
  echo "[run_tb3_robot] Warning: /dev/ttyUSB0 not found."
  echo "[run_tb3_robot] robot.launch.py expects LiDAR at /dev/ttyUSB0 (hlds_lfcd_lds_driver default)."
fi

export TURTLEBOT3_MODEL

echo "[run_tb3_robot] model=${TURTLEBOT3_MODEL} usb_port=${USB_PORT} use_sim_time=${USE_SIM_TIME}"
exec ros2 launch turtlebot3_bringup robot.launch.py \
  usb_port:="${USB_PORT}" \
  use_sim_time:="${USE_SIM_TIME}"
