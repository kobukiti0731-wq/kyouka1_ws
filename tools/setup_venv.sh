#!/usr/bin/env bash
set -e

cd "$(dirname "$0")/.."
python3 -m venv .venv
source .venv/bin/activate
pip install --upgrade pip
# Install CPU-only torch first to avoid CUDA wheels
pip install torch --index-url https://download.pytorch.org/whl/cpu
pip install -r src/rl/requirements.txt
