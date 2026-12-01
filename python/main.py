"""Run Advent of Code solutions."""

import sys
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Annotated

import typer

from aoc import Input, Solutions, client

DEFAULT_YEAR = 2026
SUBMIT_DELAY = 5
SOLUTIONS = Solutions(Path(__file__).resolve().parent / "src")

app = typer.Typer(add_completion=False, context_settings={"help_option_names": ["-h", "--help"]})


@dataclass
class SubmitState:
    submitted_before: bool = False
    stop: bool = False


def format_duration(ns: int) -> str:
    if ns < 1_000_000:
        return f"{ns / 1e3:.1f} us"
    if ns < 1_000_000_000:
        return f"{ns / 1e6:.2f} ms"
    return f"{ns / 1e9:.2f} s"


def list_solutions() -> None:
    for year in SOLUTIONS.years():
        print(f"{year}:", " ".join(f"{d:02}" for d in SOLUTIONS.days(year)))


def submit_part(
    year: int, day: int, part: int, answer: str, accepted: list[str], state: SubmitState
) -> None:
    """Accepted parts are compared locally; only unsolved parts are POSTed."""
    if part <= len(accepted):
        known = accepted[part - 1]
        print("  accepted ✓" if answer == known else f"  ✗ differs from accepted answer {known}")
        return
    if part == 2 and not accepted:
        print("  skipped: part 1 is not solved yet")
        return

    if state.submitted_before:
        time.sleep(SUBMIT_DELAY)
    state.submitted_before = True

    result = client.submit(year, day, part, answer)
    print(f"  submitted: {result}")
    if result in (client.SubmitResult.TOO_RECENT, client.SubmitResult.TOO_EARLY):
        state.stop = True


def run_day(
    year: int,
    day: int,
    only_part: int | None,
    input_file: Path | None,
    submit: bool,
    state: SubmitState,
) -> int:
    """Runs one day and returns its total solve time in nanoseconds."""
    parts = {p: fn for p, fn in SOLUTIONS.parts(year, day).items() if only_part in (None, p)}
    if not parts:
        suffix = f" part {only_part}" if only_part else ""
        raise LookupError(f"No solution for {year} day {day}{suffix}")

    raw = input_file.read_text() if input_file else client.fetch_input(year, day)
    data = Input.from_raw(raw)
    accepted = client.accepted_answers(year, day) if submit else []

    print(f"--- {year} day {day:02} ---")
    total = 0
    for part, fn in parts.items():
        start = time.perf_counter_ns()
        try:
            answer = str(fn(data))
        except NotImplementedError:
            print(f"Part {part}: not solved yet")
            continue
        elapsed = time.perf_counter_ns() - start
        total += elapsed

        print(f"Part {part}: {answer}  ({format_duration(elapsed)})")
        if submit and not state.stop:
            submit_part(year, day, part, answer, accepted, state)
    return total


@app.command(help="Run Advent of Code solutions.")
def main(
    day: Annotated[
        int | None, typer.Option("--day", "-d", min=1, max=25, help="Day to run.")
    ] = None,
    all_days: Annotated[
        bool, typer.Option("--all", "-a", help="Run every solved day of the year.")
    ] = False,
    year: Annotated[int, typer.Option("--year", "-y", help="Event year.")] = DEFAULT_YEAR,
    part: Annotated[
        int | None, typer.Option("--part", "-p", min=1, max=2, help="Only run this part.")
    ] = None,
    input_file: Annotated[
        Path | None,
        typer.Option(
            "--input",
            "-i",
            exists=True,
            dir_okay=False,
            help="Use a local file instead of fetching the input, e.g. the puzzle's example.",
        ),
    ] = None,
    submit: Annotated[
        bool,
        typer.Option(
            "--submit",
            "-s",
            help="Submit answers. Parts AoC already accepted are only compared, not resubmitted.",
        ),
    ] = False,
    list_: Annotated[
        bool, typer.Option("--list", "-l", help="List the available solutions.")
    ] = False,
) -> None:
    if list_:
        list_solutions()
        return
    if all_days and (day or input_file):
        raise typer.BadParameter("--all can't be combined with --day or --input")
    if submit and input_file:
        raise typer.BadParameter("--submit can't be combined with --input")
    if not all_days and day is None:
        raise typer.BadParameter("pass --day N or --all")

    # --all with --day was rejected above, so day is set exactly when not --all
    days = [day] if day is not None else SOLUTIONS.days(year)
    if not days:
        print(f"No solutions for {year}", file=sys.stderr)
        raise typer.Exit(1)

    state = SubmitState()
    total = 0
    failures = 0
    for d in days:
        try:
            total += run_day(year, d, part, input_file, submit, state)
        except Exception as e:  # noqa: BLE001 - keep going so --all reports every day
            print(f"Error (day {d}): {e}", file=sys.stderr)
            failures += 1
        if state.stop:
            print("Stopping: AoC is rate limiting submissions.")
            break

    if all_days:
        print(f"=== {len(days)} days, total solve time {format_duration(total)} ===")
    if failures:
        raise typer.Exit(1)


if __name__ == "__main__":
    app()
