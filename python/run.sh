#!/usr/bin/env bash
# Run solutions; all arguments are passed to main.py.
#
#   ./run.sh --day 11                 fetch input, print answers
#   ./run.sh --day 11 --submit        ...and submit them
#   ./run.sh --all --submit           every day
#   ./run.sh --day 11 -i example.txt  run against a local file
#   ./run.sh --list | --help
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec uv run --quiet --project "$ROOT_DIR" python "$ROOT_DIR/main.py" "$@"
