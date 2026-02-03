#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"
LOG_BASE="${COLCON_LOG_BASE:-}"
SYSTEM_PYTHON="${KYOUKA1_SYSTEM_PYTHON:-/usr/bin/python3}"

CLEAN=0
INSTALL_HINT="${WORKDIR}/install"
COLCON_ARGS=()
while [ $# -gt 0 ]; do
  case "$1" in
    --clean)
      CLEAN=1
      ;;
    --install-base)
      COLCON_ARGS+=("$1")
      shift
      if [ $# -eq 0 ]; then
        echo "--install-base requires a path argument" >&2
        exit 1
      fi
      INSTALL_HINT="$1"
      COLCON_ARGS+=("$1")
      ;;
    --install-base=*)
      INSTALL_HINT="${1#--install-base=}"
      COLCON_ARGS+=("$1")
      ;;
    *)
      COLCON_ARGS+=("$1")
      ;;
  esac
  shift
done

if [ ! -f "/opt/ros/${ROS_DISTRO}/setup.bash" ]; then
  echo "ROS setup not found: /opt/ros/${ROS_DISTRO}/setup.bash" >&2
  exit 1
fi
if [ ! -x "${SYSTEM_PYTHON}" ]; then
  echo "System python not found/executable: ${SYSTEM_PYTHON}" >&2
  exit 1
fi

if [ "$CLEAN" -eq 1 ]; then
  echo "[build] Removing ${WORKDIR}/build ${WORKDIR}/install ${WORKDIR}/log"
  rm -rf "${WORKDIR}/build" "${WORKDIR}/install" "${WORKDIR}/log"
fi

cd "$WORKDIR"
set +u
# shellcheck disable=SC1090
source "/opt/ros/${ROS_DISTRO}/setup.bash"
set -u

# Force ROS build tools to use system python (avoid conda/anaconda interpreter mismatch).
export COLCON_PYTHON_EXECUTABLE="${SYSTEM_PYTHON}"
export PYTHONNOUSERSITE=1

PY_CMAKE_ARGS=(
  --cmake-args
  "-DPYTHON_EXECUTABLE=${SYSTEM_PYTHON}"
)

echo "[build] Building workspace in ${WORKDIR} (ROS_DISTRO=${ROS_DISTRO})..."
if [ -n "${LOG_BASE}" ]; then
  colcon --log-base "${LOG_BASE}" build --symlink-install "${PY_CMAKE_ARGS[@]}" "${COLCON_ARGS[@]}"
else
  colcon build --symlink-install "${PY_CMAKE_ARGS[@]}" "${COLCON_ARGS[@]}"
fi

echo "[build] Done."
echo "source ${INSTALL_HINT}/setup.bash"
