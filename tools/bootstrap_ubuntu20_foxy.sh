#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SKIP_SYSTEM=0
SKIP_VENV=0
WITH_LIDAR=0
BUILD_ARGS=()

while [ $# -gt 0 ]; do
  case "$1" in
    --skip-system)
      SKIP_SYSTEM=1
      ;;
    --skip-venv)
      SKIP_VENV=1
      ;;
    --with-lidar)
      WITH_LIDAR=1
      ;;
    *)
      BUILD_ARGS+=("$1")
      ;;
  esac
  shift
done

if [ "$SKIP_SYSTEM" -eq 0 ]; then
  "${ROOT}/tools/setup_ubuntu20_foxy.sh"
  if [ "$WITH_LIDAR" -eq 1 ]; then
    "${ROOT}/tools/setup_lidar_foxy.sh"
  fi
fi

if [ "$SKIP_VENV" -eq 0 ]; then
  "${ROOT}/tools/setup_venv.sh"
fi

"${ROOT}/tools/build_foxy.sh" "${BUILD_ARGS[@]}"

echo "[bootstrap] Completed."
