#!/usr/bin/env bash
# Build (incrementally) and run the aoc binary; all arguments are passed on.
#
#   ./run.sh --day 11                 fetch input, print answers
#   ./run.sh --day 11 --submit        ...and submit them
#   ./run.sh --day 11 -i example.txt  run against a local file
#   ./run.sh --release --day 10       use the release build
#   ./run.sh --list | --help
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

PRESET="debug"
ARGS=()
for arg in "$@"; do
    if [[ "$arg" == "--release" ]]; then PRESET="release"; else ARGS+=("$arg"); fi
done

BUILD_ARGS=()
[[ "$PRESET" == "release" ]] && BUILD_ARGS+=(--release)
# Stay quiet unless the build fails, then show its full log.
if ! BUILD_LOG="$("$ROOT_DIR/build.sh" ${BUILD_ARGS[@]+"${BUILD_ARGS[@]}"} 2>&1)"; then
    echo "$BUILD_LOG" >&2
    exit 1
fi

exec "$ROOT_DIR/cmake-build-$PRESET/aoc" ${ARGS[@]+"${ARGS[@]}"}
