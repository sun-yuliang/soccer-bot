[中文](verification.md) · **English**

[sun soccer](../README.en.md) / Development and verification · [Ladder results](results.en.md) · [Local player kit](../kit/README.en.md)

# Rebuild v61 and replay a match

A rebuild checks the source and model weights. A replay checks that the referee reproduces the match from the recorded commands. To find out whether the bot would choose the same pass on another machine, ask it to make each decision again.

Run the commands from the repository root. Use Python 3.10+ and a C++17-capable g++. MSYS2 UCRT64 works on Windows and GCC works on Linux. Put the compiler and its runtime libraries on your `PATH`. Linux also needs the development files and static libraries for your GCC installation.

## 1. Verify the single-file submission

```sh
python -m pip install -r requirements.txt
python -X utf8 build.py --check
```

[build.py](../build.py) reads [22 C++ fragments](../src/) and [ten sets of weights](../models/manifest.json). It checks each weights file and the generated network, then compares the assembled bytes with [player.cpp](../player.cpp). The `--check` option leaves the release untouched.

| [Release manifest](../active-release.json) | v61 |
| --- | --- |
| Unicode characters | 262,008 of 262,144, with 136 left |
| UTF-8 bytes | 570,726 of 1,048,576 |
| SHA-256 of `player.cpp` | `5fcac1d37af72516f80967c77f8332dd58ee3020f2540c7be05730f0166a544f` |
| SHA-256 of `kit/soccer.hpp` | `06350f319523a9fcfbbfbe5aab47f9d03f66c1228feeeb374edb2a873ebf76b1` |

SHA-256 is a checksum of the file contents. Even a single line ending changes it. The submission uses LF and the referee header uses CRLF. [Git attributes](../.gitattributes) preserve the original bytes. If a check fails, use `git diff` to see whether an editor reformatted either file.

## 2. Change a tactic and build a separate bot

Find the branch you want to change in [Team::act](../src/decision.inc). To experiment with passes, start with [candidate destinations](../src/passing.inc) and [what happens after reception](../src/lookahead.inc). Some fragments continue a C++ class from the previous file. Assemble them in the [PARTS order](../build.py) before compiling.

```sh
python -X utf8 kit/build.py --init
python -X utf8 build.py --edit --out kit/build/experiment.cpp
python -X utf8 kit/play.py kit/build/experiment.cpp --preflight
python -X utf8 kit/play.py kit/build/experiment.cpp --opp player.cpp --games 2 --seed 71255
```

- Choose a new output path each time. `--edit` accepts changes to tactics and weights of the same shape while enforcing the character and byte limits. Without it, the result must match v61 exactly.
- The packer drops standalone `///` comments and strips leading indentation. It preserves the original `//` comments, blank lines and internal spaces. Each `// @model name` line marks where a network goes.
- The [weights packer](../tools/weights.py) scales each output row to 8-bit integers, compresses the bytes and embeds them in C++. The manifest checks the original parameters with `sha256` and the generated network code with `packed_sha256`. The final weights suffice to rebuild v61. The [training example](../kit/README.en.md) uses a different small network and cannot reproduce the full v61 training run.

## 3. Replay six ranked games with the referee

```sh
python -X utf8 tools/replay.py
```

The script first checks 97 pairs and the win, draw and loss totals in [results.csv](../replays/results.csv). It verifies the six replay checksums and compiles a temporary [checker](../tools/replay.cpp). The checker gives the recorded actions of all four players to the [referee](../kit/soccer.hpp) and verifies the states, scores and final digests over 7,200 steps.

Each row in `results.csv` records a platform match ID (`match`), a random seed (`seed`) and our side (`side`). The scores are `goals_for` and `goals_against`. The referee produces `digest` at the end of the game. The `sha256` column identifies the original replay file. Rows numbered 1–6 in `clip` have full replays. The other 188 games have result records only.

| Clip | Replay text | Our side | Final score |
| --- | --- | --- | --- |
| [Kickoff](https://sun-yuliang.github.io/soccer-bot/en.html#film-0) | [m_69a988b3c89929ba](../replays/m_69a988b3c89929ba.txt) | B | 13–12 |
| [Self-pass](https://sun-yuliang.github.io/soccer-bot/en.html#film-1) | [m_b2830813aed9de48](../replays/m_b2830813aed9de48.txt) | A | 8–6 |
| [Wall press](https://sun-yuliang.github.io/soccer-bot/en.html#film-2) | [m_880e605ba4e7397c](../replays/m_880e605ba4e7397c.txt) | B | 11–10 |
| [Last 31 steps](https://sun-yuliang.github.io/soccer-bot/en.html#film-3) | [m_7a7e12c63ecaeda4](../replays/m_7a7e12c63ecaeda4.txt) | B | 10–10 |
| [Interception](https://sun-yuliang.github.io/soccer-bot/en.html#film-4) | [m_efa862d84791e18c](../replays/m_efa862d84791e18c.txt) | B | 10–12 |
| [Cost of possession](https://sun-yuliang.github.io/soccer-bot/en.html#film-5) | [m_3aed560f693ecb8e](../replays/m_3aed560f693ecb8e.txt) | A | 6–7 |

Scores list our goals first. Side A takes the opening kickoff. Open [kit/viewer.html](../kit/viewer.html) locally, choose **English** and drop a file from the table into the viewer. Each `S` line records the state at the start of a step. Actions run from step 0 through 1,199. Step 1,200 shows the final state. See the [replay format](../kit/REPLAY_FORMAT.en.md).

## 4. Find decisions that differ from the timed run

```sh
python -X utf8 tools/replay.py --policy
python -X utf8 tools/replay.py --trace m_3aed560f693ecb8e
```

`--policy` asks the bot to choose both players’ actions in all six games. The reference run used UCRT64 GCC 16.2.0 with the optional search time cutoffs disabled. In **7,193 of 7,200 steps**, both commands matched the recorded timed match. The script also compares the new command checksum with the reference under those same fixed search conditions. Compiler differences in floating-point arithmetic may affect that comparison.

`--trace` prints one game’s decisions as CSV. In PowerShell 7, filter for differences with this command.

```powershell
./dev.ps1 trace m_3aed560f693ecb8e | ConvertFrom-Csv | Where-Object match -eq '0'
```

At [step 489](https://sun-yuliang.github.io/soccer-bot/en.html#film-5-489), the recorded kick was `(-284, -80)`. The local calculation chose `(-115, -192)`. A time budget can stop the online search earlier. Each decision starts from the recorded state, so this difference cannot affect the next input.

| Column | Meaning |
| --- | --- |
| `step`, `tag` | Step and local branch ID. Examples include 1 for kickoff, 2 for pass, 3 for shot, 7 for contested kick and 25 for a receiving adjustment. |
| `match` | 1 if both commands match the replay, 0 if any field differs |
| `receiver`, `flight` | Intended receiver and predicted flight time in steps for a new route. Plans can change in flight. |
| `margin`, `body` | Interception and body-contact margins used to compare routes. These values are not probabilities. |
| `recipe` | Most recent short kickoff choice, or −1 when unset |
| `ax0` through `msg1` | Two acceleration components, two kick components and a teammate message for each player |

## PowerShell 7 shortcuts

| Command | Purpose |
| --- | --- |
| `./dev.ps1 check` | Verify v61 source and weights |
| `./dev.ps1 kit` | Compile the referee, three opponents and training library |
| `./dev.ps1 verify` | Check v61, build the kit if needed and play two 200-step preflight games |
| `./dev.ps1 replay` | Check the results and replay six games |
| `./dev.ps1 policy` | Recompute both players’ commands for the six games with fixed search work |

## Contributing

Edit tactics in `src/` and keep trial builds and local replays in `kit/build/`. Commit the files needed to reproduce your change. Check both online and offline links when editing the docs. For results, identify the version, time and sample. Keep editor settings, credentials, training intermediates and bulk archives outside Git.

[Project home](../README.en.md) · [Network roles](https://sun-yuliang.github.io/soccer-bot/en.html#models)
