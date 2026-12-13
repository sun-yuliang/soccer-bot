"""Rebuild the submitted C++ file from annotated fragments and original model weights."""

import argparse
from hashlib import sha256
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent
PARTS = """
field shooting passing prediction pressure wall evaluation clock lookahead
recovery kickoff curtain tempo contest coverage team possession scramble
attack defense decision main
""".split()


def read_json(path):
    return json.loads((ROOT / path).read_text(encoding="utf-8"))


def assemble(*, frozen=True):
    from tools.weights import module

    models = read_json("models/manifest.json")
    used = set()
    lines = []
    for part in PARTS:
        path = ROOT / "src" / f"{part}.inc"
        for line in path.read_text(encoding="utf-8").splitlines():
            # Drop editorial comments and indentation only. Preserve blank lines,
            # the original // comments, literal spaces and preprocessor boundaries.
            line = line.lstrip()
            if line.startswith("///"):
                continue
            if line.startswith("// @model "):
                name = line.removeprefix("// @model ")
                if name in used or name not in models:
                    raise ValueError(f"Duplicate or unknown network in {path}: {name}")
                used.add(name)
                line = module(ROOT, name, models[name], check=frozen)
            lines.append(line)
    if used != models.keys():
        raise ValueError(f"Unused models: {models.keys() - used}")
    return ("\n".join(lines) + "\n").encode("utf-8")


def main():
    meta = read_json("active-release.json")
    release = f"v{meta['version_no']}"
    entry = ROOT / meta["source"]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--release", choices=[release], default=release)
    parser.add_argument("--edit", action="store_true", help="Build a separate, unfrozen experiment")
    target = parser.add_mutually_exclusive_group()
    target.add_argument("--check", action="store_true", help="Compare without writing a submission")
    target.add_argument("--out", type=Path, help="Write a single C++ source to a new path")
    args = parser.parse_args()
    if args.edit and not args.out:
        parser.error("--edit requires --out")
    if args.out and args.out.resolve() == entry.resolve():
        parser.error("Use a separate output file")
    raw = assemble(frozen=not args.edit)
    digest = sha256(raw).hexdigest()
    chars = len(raw.decode("utf-8"))
    limits = read_json("kit/config.json")["limits"]
    if len(raw) > limits["max_source_bytes"] or chars > limits["max_source_chars"]:
        raise ValueError(f"Submission too large: {chars} characters, {len(raw)} bytes")
    if not args.edit:
        if (digest, chars, len(raw)) != (meta["sha256"], meta["chars"], meta["bytes"]):
            raise ValueError("Rebuilt source differs from the release manifest")
        if sha256((ROOT / "kit/soccer.hpp").read_bytes()).hexdigest() != meta["rules_sha256"]:
            raise ValueError("Referee header differs from the release")
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        with args.out.open("xb") as file:
            file.write(raw)
    elif args.check or entry.exists():
        if entry.read_bytes() != raw:
            raise ValueError("player.cpp differs from the verified rebuild")
    else:
        # Restore a missing release, but never replace an existing entry silently.
        with entry.open("xb") as file:
            file.write(raw)
    print("experiment" if args.edit else release, f"{chars} chars, {len(raw)} bytes, SHA-256 {digest}")


if __name__ == "__main__":
    sys.dont_write_bytecode = True
    main()
