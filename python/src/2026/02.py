"""Advent of Code 2026, day 1."""

from collections import Counter

from aoc import Input


def parse(data: Input) -> str:
    return "".join(data.lines)


colors: dict[str, int] = {
    'r': 0,
    'o': 1,
    'y': 2,
    'g': 3,
    'b': 4,
    'v': 5,
}  

def part1(data: Input) -> int:
    path: str = parse(data)
    current: int = 0
    ans: int = 0

    for instrution in path:
        target = colors[instrution]

        distance = (target - current) % 6
        if distance == 0:
            distance = 6

        ans += distance
        current += distance

    return ans


def part2(data: Input) -> int:
    count = Counter(parse(data))

    current = 0
    ans = 0

    while sum(count.values()) > 0:
        best_color : str | None = None
        best_distance = -1

        for color, freq in count.items():
            if freq == 0:
                continue

            target = colors[color]
            distance = (target - current) % 6

            if distance == 0:
                distance = 6

            if distance > best_distance:
                best_distance = distance
                best_color = color

        ans += best_distance
        current = (current + best_distance) % 6

        if best_color is None:
            raise ValueError("No available colours")
            
        count[best_color] -= 1

    return ans


