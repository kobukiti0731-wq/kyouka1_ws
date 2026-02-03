#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

MAP_PATH="${1:-${WORKDIR}/outputs/maps/map_$(date +%Y%m%d_%H%M%S)}"

if [ "${1:-}" = "-h" ] || [ "${1:-}" = "--help" ]; then
  cat <<'USAGE'
Usage: tools/save_map.sh [map_path_without_extension]

Example:
  ./tools/save_map.sh outputs/maps/my_map
USAGE
  exit 0
fi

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

if ! ros2 pkg prefix nav2_map_server >/dev/null 2>&1; then
  echo "Package not found: nav2_map_server" >&2
  echo "Install with: ./tools/setup_lidar_foxy.sh" >&2
  exit 1
fi

mkdir -p "$(dirname "${MAP_PATH}")"
echo "[save_map] Saving map to ${MAP_PATH}.{yaml,pgm}"
exec ros2 run nav2_map_server map_saver_cli -f "${MAP_PATH}"
