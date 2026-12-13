"""Check the six v61 examples or trace decisions on their recorded observations."""

import argparse
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "replays"
# Both commands, sorted by match and step, with time cutoffs disabled (GCC 16.2, UCRT64).
ACTION_SHA256 = "fff344453908cd5a40dd5533c909a285b39263246a98987da044c86506fe6783"


def read_samples():
    meta = json.loads((ROOT / "active-release.json").read_text(encoding="utf-8"))
    for name, key in [("player.cpp", "sha256"), ("kit/soccer.hpp", "rules_sha256")]:
        if sha256((ROOT / name).read_bytes()).hexdigest() != meta[key]:
            raise ValueError(f"Release checksum mismatch: {name}")

    with (DATA / "results.csv").open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    pairs = Counter((row["seed"], row["side"]) for row in rows)
    seeds = {seed for seed, _ in pairs}
    if (len(rows) != 194 or len({r["match"] for r in rows}) != 194 or len(seeds) != 97
            or any(pairs[seed, side] != 1 for seed in seeds for side in "AB")):
        raise ValueError("Expected 97 distinct home/away pairs")
    for side, expected in [("A", (78, 18, 1)), ("B", (28, 61, 8))]:
        margin = [int(r["goals_for"]) - int(r["goals_against"]) for r in rows if r["side"] == side]
        if (sum(n > 0 for n in margin), margin.count(0), sum(n < 0 for n in margin)) != expected:
            raise ValueError(f"Unexpected win/draw/loss totals for side {side}")

    samples = [r for r in rows if r["clip"]]
    if sorted(r["clip"] for r in samples) != list("123456"):
        raise ValueError("Expected clips 1 to 6")
    for row in samples:
        mid = row["match"]
        path = DATA / f"{mid}.txt"
        if path.parent != DATA or sha256(path.read_bytes()).hexdigest() != row["sha256"]:
            raise ValueError(f"Replay checksum mismatch: {mid}")
    return sorted(samples, key=lambda r: r["match"])


def run(exe, row, trace=False):
    args = [exe]
    if trace:
        args.append("0" if row["side"] == "A" else "1")
    path = DATA / (row["match"] + ".txt")
    with path.open("rb") as source:
        return subprocess.check_output(args, stdin=source).decode("ascii").splitlines()


def replay(exe, rows):
    for row in rows:
        goals = [row["goals_for"], row["goals_against"]]
        if row["side"] == "B":
            goals.reverse()
        expected = " ".join([row["seed"], "0", *goals, row["digest"]])
        if run(exe, row) != [expected]:
            raise ValueError(f"Score, seed or digest mismatch: {row['match']}")
    print("Verified results for 97 pairs (106 wins, 79 draws, 9 losses).")
    print(f"Replayed {len(rows)} games, {1200 * len(rows):,} steps, scores and digests.")


def trace(exe, row):
    lines = run(exe, row, trace=True)
    if len(lines) != 1201:
        raise ValueError(f"Incomplete decision trace: {row['match']}")
    return lines


def verify_policy(exe, rows):
    digest = sha256()
    same = 0
    for row in rows:
        digest.update((row["match"] + "\n").encode("ascii"))
        for line in trace(exe, row)[1:]:
            fields = line.split(",", 8)
            same += int(fields[2])
            digest.update((fields[8] + "\n").encode("ascii"))
    print(f"Fixed-work action SHA-256: {digest.hexdigest()}")
    print(f"Against recorded timed games: {same:,} / {1200 * len(rows):,} steps matched.")
    if digest.hexdigest() != ACTION_SHA256:
        raise ValueError("Fixed-work decisions differ from the reference. Check compiler and platform.")
    print("All fixed-work decisions match the v61 reference.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--trace", metavar="MATCH", help="Print both players' v61 decisions as CSV")
    mode.add_argument("--policy", action="store_true", help="Compare all six games to the fixed-work reference")
    args = parser.parse_args()
    rows = read_samples()
    if args.trace:
        selected = next((r for r in rows if r["match"] == args.trace), None)
        if not selected:
            parser.error("Choose a match with a clip number in replays/results.csv")
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / ("replay.exe" if sys.platform == "win32" else "replay")
        flags = ["-DTRACE_POLICY"] if args.trace or args.policy else []
        subprocess.run(["g++", "-std=c++17", "-O2", "-include", "cassert", "-Ikit", *flags,
                        "tools/replay.cpp", "-o", exe], cwd=ROOT, check=True)
        if args.policy:
            verify_policy(exe, rows)
        elif args.trace:
            print("\n".join(trace(exe, selected)))
        else:
            replay(exe, rows)


if __name__ == "__main__":
    main()
