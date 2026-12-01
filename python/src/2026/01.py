"""Advent of Code 2026, day 1."""

from collections import Counter
from math import prod

from aoc import Input


def parse(data: Input) -> Counter:
    return Counter(int(line) for line in data.lines)
    

def part1(data: Input) -> int:
    return prod(id for id, _ in parse(data).most_common(3))


def part2(data: Input) -> int:
        return prod(id for id, _ in parse(data).most_common()[-3:])

