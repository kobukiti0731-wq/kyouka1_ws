#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

if ! python3 -m venv .venv; then
  echo "[setup_venv] python3-venv is unavailable, trying virtualenv fallback..."
  python3 -m pip install --user virtualenv
  python3 -m virtualenv .venv
fi
source .venv/bin/activate
pip install --upgrade pip
# Install a Python 3.8-compatible CPU wheel first (Ubuntu 20.04 + Foxy)
if ! pip install "torch==2.2.2" --index-url https://download.pytorch.org/whl/cpu; then
  pip install "torch>=2.0,<2.3" --index-url https://download.pytorch.org/whl/cpu
fi
# TensorBoard 2.14 expects protobuf < 5 (protobuf 5 breaks hparams plugin).
pip install "protobuf>=3.20.3,<5"
pip install -r src/rl/requirements.txt
