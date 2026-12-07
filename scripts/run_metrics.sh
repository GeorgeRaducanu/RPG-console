#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILD_DIR="$ROOT/build-metrics"
OUTPUT_DIR="$ROOT/metrics-output"

cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

python3 "$ROOT/scripts/collect_metrics.py" \
    --root "$ROOT" \
    --build-dir "$BUILD_DIR" \
    --output-dir "$OUTPUT_DIR"
