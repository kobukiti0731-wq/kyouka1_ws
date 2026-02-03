#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

DRIVER="${KYOUKA1_LIDAR_DRIVER:-auto}"
LIDAR_PORT="${KYOUKA1_LIDAR_PORT:-/dev/turtlebot_lidar}"
LIDAR_FRAME_ID="${KYOUKA1_LIDAR_FRAME_ID:-base_scan}"
RPLIDAR_BAUD="${KYOUKA1_RPLIDAR_BAUD:-115200}"

usage() {
  cat <<'USAGE'
Usage: tools/run_lidar.sh [options]

Options:
  --driver <auto|hlds|rplidar>  Driver to run (default: auto)
  --port <device>               Serial device (default: /dev/turtlebot_lidar)
  --frame-id <frame>            Laser frame id (default: base_scan)
  --baud <baudrate>             RPLIDAR baudrate (default: 115200)
  -h, --help                    Show this help
USAGE
}

while [ $# -gt 0 ]; do
  case "$1" in
    --driver)
      shift
      DRIVER="$1"
      ;;
    --port)
      shift
      LIDAR_PORT="$1"
      ;;
    --frame-id)
      shift
      LIDAR_FRAME_ID="$1"
      ;;
    --baud)
      shift
      RPLIDAR_BAUD="$1"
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

case "$DRIVER" in
  auto|hlds|rplidar)
    ;;
  *)
    echo "Unsupported --driver value: ${DRIVER}" >&2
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

if [ "$DRIVER" = "auto" ]; then
  if ros2 pkg prefix hls_lfcd_lds_driver >/dev/null 2>&1; then
    DRIVER="hlds"
  elif ros2 pkg prefix rplidar_ros >/dev/null 2>&1; then
    DRIVER="rplidar"
  else
    echo "No supported LiDAR package found. Install with ./tools/setup_lidar_foxy.sh" >&2
    exit 1
  fi
fi

if [ ! -e "$LIDAR_PORT" ] && [ "$LIDAR_PORT" = "/dev/turtlebot_lidar" ] && [ -e "/dev/ttyUSB0" ]; then
  LIDAR_PORT="/dev/ttyUSB0"
fi

if [ ! -e "$LIDAR_PORT" ]; then
  echo "LiDAR serial device not found: ${LIDAR_PORT}" >&2
  echo "Tip: run ./tools/setup_lidar_foxy.sh and reconnect LiDAR." >&2
  exit 1
fi

echo "[run_lidar] driver=${DRIVER} port=${LIDAR_PORT} frame_id=${LIDAR_FRAME_ID}"

if [ "$DRIVER" = "hlds" ]; then
  if ! ros2 pkg prefix hls_lfcd_lds_driver >/dev/null 2>&1; then
    echo "Package not found: hls_lfcd_lds_driver" >&2
    echo "Install with: ./tools/setup_lidar_foxy.sh --driver hlds" >&2
    exit 1
  fi
  exec ros2 launch hls_lfcd_lds_driver hlds_laser.launch.py \
    port:="${LIDAR_PORT}" \
    frame_id:="${LIDAR_FRAME_ID}"
fi

if ! ros2 pkg prefix rplidar_ros >/dev/null 2>&1; then
  echo "Package not found: rplidar_ros" >&2
  echo "Install with: ./tools/setup_lidar_foxy.sh --driver rplidar" >&2
  exit 1
fi

exec ros2 run rplidar_ros rplidar_composition --ros-args \
  -p serial_port:="${LIDAR_PORT}" \
  -p serial_baudrate:="${RPLIDAR_BAUD}" \
  -p frame_id:="${LIDAR_FRAME_ID}" \
  -p inverted:=false \
  -p angle_compensate:=true
