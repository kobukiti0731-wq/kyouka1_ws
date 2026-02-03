#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROOT="${KYOUKA1_WS:-$ROOT}"
TS=$(date +%Y%m%d_%H%M%S)
BACKUP_DIR="$ROOT/backups/$TS"

FILES=(
  "$ROOT/tools/run_sim.sh"
  "$ROOT/src/kyouka1_nav_rl/launch/sim.launch.py"
  "$ROOT/src/kyouka1_nav_rl/kyouka1_nav_rl/env_node.py"
  "$ROOT/src/kyouka1_nav_rl/kyouka1_nav_rl/episode_manager.py"
  "$ROOT/src/kyouka1_nav_rl/kyouka1_nav_rl/gazebo_api.py"
  "$ROOT/src/kyouka1_nav_rl/config/env.yaml"
  "$ROOT/src/rl/env_gymnasium.py"
  "$ROOT/src/kyouka1_nav_rl/models/obstacle_box/model.sdf"
  "$ROOT/src/kyouka1_nav_rl/models/goal_marker/model.sdf"
  "$ROOT/src/kyouka1_nav_rl/worlds/arena_10x10.world"
)

mkdir -p "$BACKUP_DIR"
for f in "${FILES[@]}"; do
  if [ -f "$f" ]; then
    rel="${f#$ROOT/}"
    mkdir -p "$BACKUP_DIR/$(dirname "$rel")"
    cp -a "$f" "$BACKUP_DIR/$rel"
  fi
done

echo "$BACKUP_DIR" > "$ROOT/backups/latest"
echo "Backup created: $BACKUP_DIR"
