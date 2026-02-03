#!/usr/bin/env bash
set -euo pipefail
set +u

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"
CONFIG_DEFAULT="$WORKDIR/src/kyouka1_nav_rl/config/env.yaml"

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

source "/opt/ros/${ROS_DISTRO}/setup.bash"
if [ "${KYOUKA1_SOURCE_TB3_WS:-0}" = "1" ] && [ -f "${HOME}/turtlebot3_ws/install/setup.bash" ]; then
  source "${HOME}/turtlebot3_ws/install/setup.bash"
fi
if [ -f "$INSTALL_DIR/setup.bash" ]; then
  source "$INSTALL_DIR/setup.bash"
fi
set -u

export PATH="/opt/ros/${ROS_DISTRO}/bin:/usr/bin:/bin:${PATH}"
export PYTHONNOUSERSITE=1

python3 "$WORKDIR/tools/check_env.py" \
  --config "${1:-$CONFIG_DEFAULT}"
