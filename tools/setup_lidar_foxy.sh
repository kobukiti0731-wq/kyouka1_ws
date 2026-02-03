#!/usr/bin/env bash
set -euo pipefail

ROS_DISTRO="${ROS_DISTRO:-foxy}"
DRIVER="${KYOUKA1_LIDAR_DRIVER:-auto}"
TARGET_USER="${SUDO_USER:-${USER:-}}"
SKIP_APT=0
SKIP_UDEV=0

usage() {
  cat <<'USAGE'
Usage: tools/setup_lidar_foxy.sh [options]

Options:
  --driver <auto|hlds|rplidar>  LiDAR driver to prioritize (default: auto)
  --user <linux_user>           User to add into dialout group
  --skip-apt                    Skip apt package installation
  --skip-udev                   Skip udev rule setup
  -h, --help                    Show this help
USAGE
}

while [ $# -gt 0 ]; do
  case "$1" in
    --driver)
      shift
      if [ $# -eq 0 ]; then
        echo "--driver requires a value" >&2
        exit 1
      fi
      DRIVER="$1"
      ;;
    --user)
      shift
      if [ $# -eq 0 ]; then
        echo "--user requires a value" >&2
        exit 1
      fi
      TARGET_USER="$1"
      ;;
    --skip-apt)
      SKIP_APT=1
      ;;
    --skip-udev)
      SKIP_UDEV=1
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

if [ "$EUID" -eq 0 ]; then
  SUDO=""
else
  if ! command -v sudo >/dev/null 2>&1; then
    echo "sudo not found; run this script as root or install sudo." >&2
    exit 1
  fi
  SUDO="sudo"
fi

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
      echo "[setup_lidar] Skipping unavailable package: $pkg"
    fi
  done
  if [ "${#found[@]}" -gt 0 ]; then
    run_root apt-get install -y "${found[@]}"
  fi
}

if [ "$SKIP_APT" -eq 0 ]; then
  export DEBIAN_FRONTEND=noninteractive
  echo "[setup_lidar] Installing LiDAR/SLAM packages (ROS_DISTRO=${ROS_DISTRO})..."
  run_root apt-get update

  DRIVER_PKGS=()
  if [ "$DRIVER" = "auto" ] || [ "$DRIVER" = "hlds" ]; then
    DRIVER_PKGS+=("ros-${ROS_DISTRO}-hls-lfcd-lds-driver")
  fi
  if [ "$DRIVER" = "auto" ] || [ "$DRIVER" = "rplidar" ]; then
    DRIVER_PKGS+=("ros-${ROS_DISTRO}-rplidar-ros")
  fi

  install_available_packages \
    "ros-${ROS_DISTRO}-turtlebot3-bringup" \
    "ros-${ROS_DISTRO}-laser-filters" \
    "ros-${ROS_DISTRO}-slam-toolbox" \
    "ros-${ROS_DISTRO}-cartographer" \
    "ros-${ROS_DISTRO}-cartographer-ros" \
    "ros-${ROS_DISTRO}-turtlebot3-cartographer" \
    "ros-${ROS_DISTRO}-navigation2" \
    "ros-${ROS_DISTRO}-nav2-map-server" \
    "${DRIVER_PKGS[@]}"
fi

if [ "$SKIP_UDEV" -eq 0 ]; then
  echo "[setup_lidar] Writing udev rules: /etc/udev/rules.d/99-kyouka1-lidar.rules"
  tmp_rules="$(mktemp)"
  cat > "$tmp_rules" <<'RULES'
# TurtleBot3 LDS / RPLIDAR common USB-serial adapters
SUBSYSTEM=="tty", ATTRS{idVendor}=="10c4", ATTRS{idProduct}=="ea60", MODE:="0660", GROUP:="dialout", SYMLINK+="turtlebot_lidar"
SUBSYSTEM=="tty", ATTRS{idVendor}=="0403", ATTRS{idProduct}=="6001", MODE:="0660", GROUP:="dialout", SYMLINK+="turtlebot_lidar"
SUBSYSTEM=="tty", ATTRS{idVendor}=="1a86", ATTRS{idProduct}=="7523", MODE:="0660", GROUP:="dialout", SYMLINK+="turtlebot_lidar"
RULES
  run_root install -m 644 "$tmp_rules" /etc/udev/rules.d/99-kyouka1-lidar.rules
  rm -f "$tmp_rules"

  run_root udevadm control --reload-rules
  run_root udevadm trigger
fi

if [ -n "$TARGET_USER" ] && id "$TARGET_USER" >/dev/null 2>&1; then
  if id -nG "$TARGET_USER" | tr ' ' '\n' | grep -qx 'dialout'; then
    echo "[setup_lidar] User '${TARGET_USER}' is already in dialout group."
  else
    echo "[setup_lidar] Adding '${TARGET_USER}' to dialout group..."
    run_root usermod -aG dialout "$TARGET_USER"
    echo "[setup_lidar] Re-login is required for group update to take effect."
  fi
else
  echo "[setup_lidar] Skipping dialout group update (unknown user: ${TARGET_USER})."
fi

echo "[setup_lidar] Done."
echo "[setup_lidar] Next: reconnect LiDAR USB and run ./tools/run_lidar.sh"
