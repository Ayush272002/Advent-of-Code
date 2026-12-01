"""Finds and loads solutions.

A solution is a file ``src/<year>/<day>.py`` (e.g. ``src/2025/11.py``) that
defines ``part1(data: Input)`` and/or ``part2(data: Input)``. A missing
function means that part isn't solved yet.
"""

import importlib.util
from collections.abc import Callable
from dataclasses import dataclass, field
from pathlib import Path
from types import ModuleType
from typing import Any


@dataclass(frozen=True)
class Input:
    raw: str
    lines: list[str] = field(default_factory=list)

    @classmethod
    def from_raw(cls, raw: str) -> Input:
        return cls(raw, [line for line in raw.splitlines() if line])


type PartFn = Callable[[Input], Any]


class Solutions:
    def __init__(self, root: Path) -> None:
        self.root = root

    def _path(self, year: int, day: int) -> Path:
        return self.root / str(year) / f"{day:02}.py"

    def years(self) -> list[int]:
        return sorted(int(p.name) for p in self.root.iterdir() if p.is_dir() and p.name.isdigit())

    def days(self, year: int) -> list[int]:
        year_dir = self.root / str(year)
        if not year_dir.is_dir():
            return []
        return sorted(int(p.stem) for p in year_dir.glob("[0-9][0-9].py"))

    def _load(self, year: int, day: int) -> ModuleType | None:
        path = self._path(year, day)
        if not path.is_file():
            return None
        spec = importlib.util.spec_from_file_location(f"solutions.y{year}.d{day:02}", path)
        assert spec and spec.loader
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        return module

    def parts(self, year: int, day: int) -> dict[int, PartFn]:
        module = self._load(year, day)
        if module is None:
            return {}
        return {p: fn for p in (1, 2) if callable(fn := getattr(module, f"part{p}", None))}
