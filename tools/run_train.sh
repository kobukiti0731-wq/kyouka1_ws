#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORKDIR="${KYOUKA1_WS:-$ROOT}"
INSTALL_DIR="${KYOUKA1_INSTALL:-${WORKDIR}/install}"
ROS_DISTRO="${ROS_DISTRO:-foxy}"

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

if [ ! -f "${WORKDIR}/.venv/bin/activate" ]; then
  echo "Python venv not found: ${WORKDIR}/.venv" >&2
  echo "Run ${WORKDIR}/tools/setup_venv.sh first." >&2
  exit 1
fi
VENV_PYTHON="${WORKDIR}/.venv/bin/python3"
if [ ! -x "${VENV_PYTHON}" ]; then
  echo "Python executable not found: ${VENV_PYTHON}" >&2
  echo "Run ${WORKDIR}/tools/setup_venv.sh first." >&2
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

# Avoid picking up conda/user-site packages; always run with workspace venv python.
export PATH="/opt/ros/${ROS_DISTRO}/bin:/usr/bin:/bin:${PATH}"
export PYTHONNOUSERSITE=1

RUN_ID="${1:-run_001}"
EPISODES="${2:-}"
CONFIG="${3:-${WORKDIR}/src/rl/configs/ppo.yaml}"

if [ "${KYOUKA1_SKIP_INIT:-0}" != "1" ]; then
  INIT_TIMEOUT="${KYOUKA1_INIT_TIMEOUT:-10}"
  INIT_RETRIES="${KYOUKA1_INIT_RETRIES:-30}"
  echo "[run_train] Waiting for env readiness (timeout=${INIT_TIMEOUT}s retries=${INIT_RETRIES})..."
  if ! /usr/bin/python3 "${WORKDIR}/tools/init_env.py" --timeout "${INIT_TIMEOUT}" --retries "${INIT_RETRIES}"; then
    echo "[run_train] Env is not ready. Ensure ./tools/run_sim.sh is running and /scan /odom are available." >&2
    exit 1
  fi
fi

if [ -n "${EPISODES}" ]; then
  "${VENV_PYTHON}" "${WORKDIR}/src/rl/train_ppo.py" --config "${CONFIG}" --run_id "${RUN_ID}" --episodes "${EPISODES}"
else
  "${VENV_PYTHON}" "${WORKDIR}/src/rl/train_ppo.py" --config "${CONFIG}" --run_id "${RUN_ID}"
fi
