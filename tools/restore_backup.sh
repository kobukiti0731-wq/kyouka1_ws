#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROOT="${KYOUKA1_WS:-$ROOT}"
BACKUP_DIR="${1:-}"
if [ -z "$BACKUP_DIR" ]; then
  if [ -f "$ROOT/backups/latest" ]; then
    BACKUP_DIR=$(cat "$ROOT/backups/latest")
  else
    echo "Usage: $0 /path/to/backup_dir" >&2
    exit 1
  fi
fi

if [ ! -d "$BACKUP_DIR" ]; then
  echo "Backup dir not found: $BACKUP_DIR" >&2
  exit 1
fi

cd "$BACKUP_DIR"
find . -type f | while read -r rel; do
  src="$BACKUP_DIR/$rel"
  dst="$ROOT/$rel"
  mkdir -p "$(dirname "$dst")"
  cp -a "$src" "$dst"
done

echo "Restored from: $BACKUP_DIR"
