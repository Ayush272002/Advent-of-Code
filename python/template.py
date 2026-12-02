"""Advent of Code <YEAR>, day <DAY>.

Copy to src/<YEAR>/<DD>.py, e.g.  cp template.py src/2026/02.py

    ./run.sh -d 2 -i example.txt      try it on the puzzle's example
    ./run.sh -d 2                     run on your real input
    ./run.sh -d 2 -s                  ...and submit

`data.raw` is the input exactly as downloaded, `data.lines` its non-empty lines.
Each part returns the answer (anything that prints as it should be submitted).
A part that raises NotImplementedError shows as "not solved yet" and is never
submitted.
"""

from aoc import Input


def parse(data: Input) -> list[str]:
    return data.lines


def part1(data: Input) -> int:
    _items = parse(data)
    raise NotImplementedError


def part2(data: Input) -> int:
    _items = parse(data)
    raise NotImplementedError
