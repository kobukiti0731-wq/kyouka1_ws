#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

if [ "${ROS_DISTRO}" != "foxy" ]; then
  echo "Warning: this script is tuned for ROS 2 Foxy (current ROS_DISTRO=${ROS_DISTRO})." >&2
fi

if [ -r /etc/os-release ]; then
  # shellcheck disable=SC1091
  source /etc/os-release
  if [ "${VERSION_ID:-}" != "20.04" ]; then
    echo "Warning: expected Ubuntu 20.04, detected ${PRETTY_NAME:-unknown}." >&2
  fi
fi

if [ "$EUID" -eq 0 ]; then
  SUDO=""
else
  if ! command -v sudo >/dev/null 2>&1; then
    echo "sudo not found; run this script as root or install sudo." >&2
    exit 1
  fi
  SUDO="sudo"
fi

export DEBIAN_FRONTEND=noninteractive

run_root() {
  if [ -n "$SUDO" ]; then
    $SUDO "$@"
  else
    "$@"
  fi
}

install_available_packages() {
  local pkgs=("$@")
  local found=()
  local pkg
  for pkg in "${pkgs[@]}"; do
    if apt-cache show "$pkg" >/dev/null 2>&1; then
      found+=("$pkg")
    else
      echo "[setup] Skipping unavailable package: $pkg"
    fi
  done
  if [ "${#found[@]}" -gt 0 ]; then
    run_root apt-get install -y "${found[@]}"
  fi
}

echo "[setup] Installing base system packages..."
run_root apt-get update
run_root apt-get install -y \
  curl \
  gnupg2 \
  lsb-release \
  ca-certificates \
  software-properties-common \
  build-essential \
  cmake \
  git \
  python3-pip \
  python3-venv \
  python3-empy \
  python3.8-venv \
  python3-colcon-common-extensions \
  python3-rosdep \
  python3-vcstool

if [ ! -f /etc/apt/sources.list.d/ros2.list ]; then
  echo "[setup] Adding ROS 2 apt repository..."
  tmp_key="$(mktemp)"
  curl -fsSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key -o "$tmp_key"
  run_root install -m 644 "$tmp_key" /usr/share/keyrings/ros-archive-keyring.gpg
  rm -f "$tmp_key"
  arch="$(dpkg --print-architecture)"
  codename="$(lsb_release -cs)"
  echo "deb [arch=${arch} signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu ${codename} main" \
    | run_root tee /etc/apt/sources.list.d/ros2.list >/dev/null
fi

echo "[setup] Installing ROS 2 Foxy + Gazebo/TurtleBot3 packages..."
run_root apt-get update
run_root apt-get install -y \
  "ros-${ROS_DISTRO}-desktop" \
  "ros-${ROS_DISTRO}-gazebo-ros-pkgs" \
  "ros-${ROS_DISTRO}-gazebo-msgs" \
  "ros-${ROS_DISTRO}-turtlebot3-gazebo" \
  "ros-${ROS_DISTRO}-turtlebot3-description"

echo "[setup] Installing optional TurtleBot3 LiDAR/SLAM packages..."
install_available_packages \
  "ros-${ROS_DISTRO}-turtlebot3-bringup" \
  "ros-${ROS_DISTRO}-hls-lfcd-lds-driver" \
  "ros-${ROS_DISTRO}-rplidar-ros" \
  "ros-${ROS_DISTRO}-laser-filters" \
  "ros-${ROS_DISTRO}-slam-toolbox" \
  "ros-${ROS_DISTRO}-cartographer" \
  "ros-${ROS_DISTRO}-cartographer-ros" \
  "ros-${ROS_DISTRO}-turtlebot3-cartographer" \
  "ros-${ROS_DISTRO}-navigation2" \
  "ros-${ROS_DISTRO}-nav2-map-server"

if [ ! -f /etc/ros/rosdep/sources.list.d/20-default.list ]; then
  echo "[setup] Initializing rosdep..."
  run_root rosdep init || true
fi

echo "[setup] Updating rosdep..."
rosdep update

if [ ! -f "/opt/ros/${ROS_DISTRO}/setup.bash" ]; then
  echo "ROS setup script not found: /opt/ros/${ROS_DISTRO}/setup.bash" >&2
  exit 1
fi

set +u
# shellcheck disable=SC1090
source "/opt/ros/${ROS_DISTRO}/setup.bash"
set -u

echo "[setup] Installing workspace dependencies with rosdep..."
rosdep install --from-paths "${ROOT}/src" --ignore-src --rosdistro "${ROS_DISTRO}" -r -y

echo "[setup] Completed Ubuntu 20.04 + ROS 2 Foxy system setup."
