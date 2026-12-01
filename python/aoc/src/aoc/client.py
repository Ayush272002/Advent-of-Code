"""Talks to adventofcode.com using the AOC_SESSION cookie.

The session is read from the environment, falling back to python/.env.
"""

import os
import re
from enum import StrEnum
from functools import cache
from pathlib import Path

import httpx
from dotenv import dotenv_values

BASE_URL = "https://adventofcode.com"
USER_AGENT = "Python/httpx AdventOfCodeClient (github.com/Ayush272002)"
ENV_FILE = Path(__file__).resolve().parents[3] / ".env"

_ACCEPTED = re.compile(r"Your puzzle answer was <code>([^<]*)</code>")


class SubmitResult(StrEnum):
    CORRECT = "correct"
    INCORRECT = "incorrect"
    TOO_RECENT = "answered too recently, wait and retry"
    WRONG_LEVEL = "wrong level (already solved, or part 1 not solved yet)"
    TOO_EARLY = "puzzle not unlocked yet"
    UNKNOWN = "unknown response"


@cache
def _session() -> str:
    session = os.environ.get("AOC_SESSION") or dotenv_values(ENV_FILE).get("AOC_SESSION")
    if not session:
        raise RuntimeError(f"AOC_SESSION not set (looked in {ENV_FILE})")
    return session


@cache
def _http() -> httpx.Client:
    return httpx.Client(
        base_url=BASE_URL,
        cookies={"session": _session()},
        headers={"User-Agent": USER_AGENT},
        timeout=30,
    )


def _get(path: str) -> str:
    response = _http().get(path)
    response.raise_for_status()
    return response.text


def fetch_input(year: int, day: int) -> str:
    return _get(f"/{year}/day/{day}/input")


def accepted_answers(year: int, day: int) -> list[str]:
    """Answers AoC already accepted: index 0 is part 1, index 1 is part 2."""
    return _ACCEPTED.findall(_get(f"/{year}/day/{day}"))


def submit(year: int, day: int, part: int, answer: str) -> SubmitResult:
    response = _http().post(f"/{year}/day/{day}/answer", data={"level": part, "answer": answer})
    response.raise_for_status()
    text = response.text.lower()

    if "that's the right answer" in text:
        return SubmitResult.CORRECT
    if "that's not the right answer" in text:
        return SubmitResult.INCORRECT
    if "you gave an answer too recently" in text:
        return SubmitResult.TOO_RECENT
    if "don't seem to be solving the right level" in text:
        return SubmitResult.WRONG_LEVEL
    if "please don't repeatedly request this endpoint" in text:
        return SubmitResult.TOO_EARLY
    return SubmitResult.UNKNOWN
