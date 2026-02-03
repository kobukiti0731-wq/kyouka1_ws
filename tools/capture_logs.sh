#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROOT="${KYOUKA1_WS:-$ROOT}"
TAG="${1:-before}"
TS=$(date +%Y%m%d_%H%M%S)
DEST="$ROOT/logs/$TAG/$TS"

mkdir -p "$DEST"
if [ -d "${HOME}/.ros/log" ]; then
  cp -a "${HOME}/.ros/log/"* "$DEST" 2>/dev/null || true
fi

if [ -f /tmp/kyouka1_sim.log ]; then
  cp -a /tmp/kyouka1_sim.log "$DEST/kyouka1_sim.log" || true
fi

echo "Saved logs to: $DEST"
