#!/usr/bin/env bash
# Builds the game from two git refs and feeds both the same input scenarios
# (tests/parity/*.txt). The test passes when every scenario prints exactly
# the same output on both refs.
#
# Usage: scripts/parity_test.sh [REF_A] [REF_B]
#        (defaults: origin/main and origin/main_dp)
# Set CXX to pick the compiler; it must support C++17 (<variant>).
set -euo pipefail

REF_A=${1:-origin/main}
REF_B=${2:-origin/main_dp}
CXX=${CXX:-g++}
ROOT=$(cd "$(dirname "$0")/.." && pwd)
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

build() {
    local ref=$1 dir=$2 sources
    mkdir -p "$dir"
    git -C "$ROOT" archive "$ref" src CMakeLists.txt | tar -x -C "$dir"
    sources=$(sed -n '/add_executable/,/)/p' "$dir/CMakeLists.txt" |
        grep -o 'src/[^ )]*\.cpp')
    # Static C++ runtime: on Windows an older libstdc++ DLL earlier in PATH
    # (e.g. C:\MinGW\bin) would otherwise crash the binary at startup.
    # shellcheck disable=SC2086  # one word per source file
    (cd "$dir" && "$CXX" -std=c++17 -I src $sources \
        -static-libstdc++ -static-libgcc -o game)
}

# Runs one binary on the scenario input; a crash fails the whole test, so two
# binaries that both die cannot pass as "identical".
run_game() {
    local binary=$1 output=$2 status=0
    "$binary" < "$WORK/input" > "$output" 2>&1 || status=$?
    if [ "$status" -ne 0 ]; then
        echo "CRASH    $name ($binary, exit $status)"
        return 1
    fi
}

echo "Building $REF_A ..."
build "$REF_A" "$WORK/a"
echo "Building $REF_B ..."
build "$REF_B" "$WORK/b"

failed=0
for scenario in "$ROOT"/tests/parity/*.txt; do
    name=$(basename "$scenario" .txt)
    # Drop comment lines and Windows line endings.
    grep -v '^#' "$scenario" | tr -d '\r' > "$WORK/input"
    if ! run_game "$WORK/a/game" "$WORK/out_a" ||
        ! run_game "$WORK/b/game" "$WORK/out_b"; then
        failed=1
        continue
    fi

    if cmp -s "$WORK/out_a" "$WORK/out_b"; then
        echo "IDENTIC  $name"
    else
        echo "DIFERIT  $name"
        diff "$WORK/out_a" "$WORK/out_b" | head -20 || true
        failed=1
    fi
done

exit "$failed"
