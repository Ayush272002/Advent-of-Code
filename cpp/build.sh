#!/usr/bin/env bash
# Build every solution into a single `aoc` binary.
#
#   ./build.sh            debug build   -> cmake-build-debug/aoc
#   ./build.sh --release  release build -> cmake-build-release/aoc
#   ./build.sh clean      remove build directories
#   ./build.sh format     clang-format all sources
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT_DIR"

PRESET="debug"
COMMAND="build"
for arg in "$@"; do
    case "$arg" in
        --release) PRESET="release" ;;
        build|clean|format) COMMAND="$arg" ;;
        -h|--help|help)
            sed -n '2,8p' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *)
            echo "Unknown argument: $arg" >&2
            exit 1
            ;;
    esac
done

case "$COMMAND" in
    clean)
        rm -rf cmake-build-debug cmake-build-release
        ;;
    format)
        find "$ROOT_DIR" \( -path "*/cmake-build-*" -o -path "*/.venv" \) -prune -o \
            -type f \( -name "*.cpp" -o -name "*.hpp" \) -print0 \
            | xargs -0 clang-format -i
        ;;
    build)
        uv sync --quiet          # provides .venv/bin/conan for the presets
        if [[ ! -f "cmake-build-$PRESET/build.ninja" ]]; then
            cmake --preset "$PRESET"
        fi
        cmake --build --preset "$PRESET"
        ;;
esac
