#!/usr/bin/env bash
set -euo pipefail

ROOT="/home/user/kyouka1_ws"
TAG="${1:-before}"
TS=$(date +%Y%m%d_%H%M%S)
DEST="$ROOT/logs/$TAG/$TS"

mkdir -p "$DEST"
if [ -d /home/user/.ros/log ]; then
  cp -a /home/user/.ros/log/* "$DEST" 2>/dev/null || true
fi

if [ -f /tmp/kyouka1_sim.log ]; then
  cp -a /tmp/kyouka1_sim.log "$DEST/kyouka1_sim.log" || true
fi

echo "Saved logs to: $DEST"
