#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"
KYOUKA1_ROBOT_SOURCE="${KYOUKA1_ROBOT_SOURCE:-tb3}"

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
if [ "${KYOUKA1_SOURCE_TB3_WS:-0}" = "1" ] && [ -f "${HOME}/turtlebot3_ws/install/setup.bash" ]; then
  source "${HOME}/turtlebot3_ws/install/setup.bash"
fi
if [ -f "${INSTALL_DIR}/setup.bash" ]; then
  source "${INSTALL_DIR}/setup.bash"
fi
set -u

export KYOUKA1_ROBOT_SOURCE
if [ "${KYOUKA1_ROBOT_SOURCE}" = "tb3" ]; then
  if ! ros2 pkg prefix turtlebot3_gazebo >/dev/null 2>&1; then
    echo "turtlebot3_gazebo package not found." >&2
    echo "Install: sudo apt install ros-${ROS_DISTRO}-turtlebot3-gazebo" >&2
    echo "Or fallback: KYOUKA1_ROBOT_SOURCE=bundled ./tools/run_sim.sh" >&2
    exit 1
  fi
fi

# Prevent /usr/bin/env python3 scripts from resolving to conda python.
export PATH="/opt/ros/${ROS_DISTRO}/bin:/usr/bin:/bin:${PATH}"
export PYTHONNOUSERSITE=1
export TURTLEBOT3_MODEL="${TURTLEBOT3_MODEL:-burger}"
ros2 launch kyouka1_nav_rl sim.launch.py "$@"
