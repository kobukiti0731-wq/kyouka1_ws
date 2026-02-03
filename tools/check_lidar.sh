#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

TOPIC="${KYOUKA1_LIDAR_TOPIC:-/scan}"
TIMEOUT_SEC="${KYOUKA1_LIDAR_TIMEOUT:-10}"
HZ_WINDOW="${KYOUKA1_LIDAR_HZ_WINDOW:-20}"

usage() {
  cat <<'USAGE'
Usage: tools/check_lidar.sh [options]

Options:
  --topic <name>       LaserScan topic (default: /scan)
  --timeout <seconds>  Timeout for one-shot checks (default: 10)
  --hz-window <count>  Sample window for ros2 topic hz (default: 20)
  -h, --help           Show this help
USAGE
}

while [ $# -gt 0 ]; do
  case "$1" in
    --topic)
      shift
      TOPIC="$1"
      ;;
    --timeout)
      shift
      TIMEOUT_SEC="$1"
      ;;
    --hz-window)
      shift
      HZ_WINDOW="$1"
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

echo "[check_lidar] topic=${TOPIC} timeout=${TIMEOUT_SEC}s"
if ! timeout "${TIMEOUT_SEC}" ros2 topic echo --once "${TOPIC}" >/tmp/kyouka1_lidar_once.txt 2>&1; then
  echo "[check_lidar] Failed to receive LaserScan on ${TOPIC} within ${TIMEOUT_SEC}s." >&2
  echo "[check_lidar] Check driver process, USB port, and permissions." >&2
  exit 1
fi

if ! ros2 topic info "${TOPIC}" | grep -q 'sensor_msgs/msg/LaserScan'; then
  echo "[check_lidar] ${TOPIC} is not LaserScan." >&2
  ros2 topic info "${TOPIC}" >&2
  exit 1
fi

echo "[check_lidar] One LaserScan message received. Measuring frequency..."
timeout "${TIMEOUT_SEC}" ros2 topic hz "${TOPIC}" -w "${HZ_WINDOW}" || true

echo "[check_lidar] OK"
