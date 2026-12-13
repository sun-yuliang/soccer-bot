[中文](README.md) · **English**

[sun soccer](../README.en.md) / Player kit · [Rules](RULES.en.md) · [Replay format](REPLAY_FORMAT.en.md)

# Play a match with the local referee

This directory contains the referee, three practice bots, replay viewer and training example from the official [meow-ai-arena](https://github.com/chen-006/meow-ai-arena) player kit. The build scripts support Windows and Linux. The [soccer.hpp](soccer.hpp) bundled with v61 defines the rules. The [upstream MIT License](LICENSE) applies.

## Compile and play

Run from the `soccer-bot` root with Python 3.10+ and g++ supporting C++17. Running the packed bot requires only the Python standard library.

```sh
python -X utf8 kit/build.py --init
python -X utf8 kit/play.py player.cpp --preflight
python -X utf8 kit/play.py player.cpp --opp midfield --games 2 --seed 42 --replay kit/build/demo.txt
```

Preflight plays two 200-step games. One opponent retires during the second. Look for two `PASS` lines. The last command gives each team the opening kickoff once and saves `demo_g1.txt` and `demo_g2.txt`. Open [viewer.html](viewer.html) in a browser, select **English**, then drop either file into the viewer.

| Task | Command from the repository root |
| --- | --- |
| Compile just v61 | `python -X utf8 kit/build.py player.cpp` |
| Test the starter against the baseline | `python -X utf8 kit/play.py kit/template.cpp --opp baseline` |
| Defend the first kickoff against the strongest practice bot | `python -X utf8 kit/play.py player.cpp --opp sparring --swap` |
| Verify the six ranked games | `python -X utf8 tools/replay.py` |

The [builder](build.py) writes the referee, opponents and training library to `kit/build/`. Windows uses `.exe` programs and `soccer_env.dll`. Linux uses `soccer_env.so`. The [match runner](play.py) caches a bot based on the source, referee header and compiler options. When changing compilers, clear the old build cache and initialize the kit again.

The local referee runs player programs directly. Run only code and executables you trust.

## Check the training environment

Initialize the kit first. Then generate random parameters with NumPy, use the [training environment](train/soccer_env.py), export an example bot and run preflight.

```sh
python -m pip install -r requirements.txt
python -X utf8 kit/train/train_example.py --random-export
python -X utf8 kit/train/pack_tensors.py --weights kit/build/player_nn.npz --out kit/build/sample.cpp --enc i8 --inline-nnfeat
```

With PyTorch installed, you can try a short reinforcement learning run. The example adjusts movement and kicking choices using rewards from simulated matches.

```sh
python -X utf8 kit/train/train_example.py --minutes 2 --games 32 --threads 4 --out kit/build/practice.cpp
```

The [example network](train/train_example.py) uses 48 features, a [packer](train/pack_tensors.py) and an [inference template](train/infer_template.cpp). The ten v61 networks use their own [manifest](../models/manifest.json) and [packer](../tools/weights.py). Rebuilding v61 requires only the final weights. See [development and verification](../docs/verification.en.md).

## Online API

No account is required for local games. Read the [client](rank_cli.py) help offline with `python -X utf8 kit/rank_cli.py --help`. Private requests read `MEOW_TOKEN` from the current process environment. Keep credentials out of source control and logs.

Both trial games and submissions contact the platform. A submission creates a ranked version. Review the [originality rules and API guide](AGENTS.en.md) first.
