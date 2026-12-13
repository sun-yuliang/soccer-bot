[中文](README.md) · **English**

# Sun Soccer v61

[![sun soccer v61 reached #1 in 2v2 soccer. Watch the equalizer with five steps left.](docs/assets/sun-soccer.en.svg)](https://sun-yuliang.github.io/soccer-bot/en.html#film-3-1195)

**[Watch the plays](https://sun-yuliang.github.io/soccer-bot/en.html) · [Ladder results](docs/results.en.md) · [Decision code](src/decision.inc) · [Build and verify](docs/verification.en.md)**

Five steps left, down 9–10. A defender is guarding the goal. Player 1 aims just inside the top post. On the last step, the ball’s center clears the line by **six coordinate units**. Final score, 10–10. [Watch from the restart →](https://sun-yuliang.github.io/soccer-bot/en.html#film-3)

sun soccer is a C++17 bot for 2v2 soccer. Two independent processes each control one player. Both plan the moves for the entire team, then each executes its own half of the plan. **The message they send each other is always zero.** Watch them combine a back pass, two crossing runs and a long shot.

## Ladder results

At 03:42:59 on December 14, 2026 (UTC+8), **v61 ranked first on the [2v2 soccer ladder](https://arena.meowllm.top/rank/soccer/)** under the name “Sun的足球队” (Sun’s team). The table records that snapshot. Results and active versions change over time.

| Rating | Rated games | Goal difference per game | Possession | 99th percentile step time |
| ---: | ---: | ---: | ---: | ---: |
| 2,349 ± 69 | 184 | +0.84 | 55.8% | 2.4 ms |

In a separate snapshot, v61 earned **more than half the available points against each of the next eight teams**. It scored 37 points in 56 games, or **66.1%** of the maximum. A win earns one point, a draw half a point, and a loss zero. Read across the first row. The number below each percentage is the game count.

[![Point shares against ranks 2 through 9 were 56%, 56%, 67%, 75%, 69%, 69%, 67% and 75%.](docs/assets/head-to-head-v61.png)](docs/assets/head-to-head-v61.png)

<details>
<summary>View the full-resolution 2v2 leaderboard</summary>

[![sun soccer v61 in first place after 184 rated games](docs/assets/leaderboard-v61.png)](docs/assets/leaderboard-v61.png)

</details>

[See both original screenshots and the numbers behind them](docs/results.en.md), including why the separate archive of 194 ranked games covers a different set of matches.

## Six plays, from the pitch to the code

| Clip | What to watch | Implementation |
| --- | --- | --- |
| [Kickoff](https://sun-yuliang.github.io/soccer-bot/en.html#film-0) | Player 0 kicks backward and runs forward. Who gets there 11 steps later? | [Receiving a pass](src/possession.inc) |
| [Self-pass](https://sun-yuliang.github.io/soccer-bot/en.html#film-1-825) | Five units out of reach, then a shot one step later | [Adjusting a run](src/defense.inc) |
| [Wall press](https://sun-yuliang.github.io/soccer-bot/en.html#film-2-155) | Three players crowd the wall, leaving a long shot for the fourth | [Contested kicks](src/contest.inc) |
| [Last 31 steps](https://sun-yuliang.github.io/soccer-bot/en.html#film-3) | Why wait a step at kickoff when trailing by one? | [Late kickoffs](src/attack.inc) |
| [Interception](https://sun-yuliang.github.io/soccer-bot/en.html#film-4-316) | Two defenders collide. The receiving spot becomes the opponent’s shooting spot. | [Checking for blocks](src/shooting.inc) |
| [Cost of possession](https://sun-yuliang.github.io/soccer-bot/en.html#film-5-489) | The replay and the local calculation choose different passes | [Attacking decisions](src/attack.inc) |

The [interactive guide](https://sun-yuliang.github.io/soccer-bot/en.html) lets you step through each play, hide the ball’s future path and explore how the score and clock affect decisions. For offline viewing, download the repository and open [docs/en.html](docs/en.html) in a browser. For all 1,200 steps, open [kit/viewer.html](kit/viewer.html), select **English** and drag in a `.txt` file from [replays/](replays/).

## Play two local matches

You need **Python 3.10+** and **g++ with C++17 support** on your path. Use MSYS2 UCRT64 on Windows or GCC on Linux. Substitute `python3` if that is the command your system provides.

```sh
git clone https://github.com/sun-yuliang/soccer-bot.git
cd soccer-bot
python -X utf8 kit/build.py --init
python -X utf8 kit/play.py player.cpp --opp sparring --games 2 --seed 71255 --replay kit/build/demo.txt
```

The teams switch sides and play the same seed twice, taking the first kickoff once each. The terminal shows the score, timings and faults. The replays are `kit/build/demo_g1.txt` and `kit/build/demo_g2.txt`. Try `baseline` or `midfield` for the other two opponents.

All ten networks are embedded in [player.cpp](player.cpp). Playing locally requires no NumPy, PyTorch or account. To rebuild the exact submission from source, run these two additional commands.

```sh
python -m pip install -r requirements.txt
python -X utf8 build.py --check
```

## Find your way around the code

Start at [main.inc](src/main.inc) and follow one step through [Team::act](src/decision.inc). If nobody can kick, the bot checks whether the planned reception is still feasible. If someone can kick, it checks who has possession and whether the opponent can challenge.

| Question | Start here |
| --- | --- |
| How does the bot choose a pass? | [Candidates](src/passing.inc) → [Lookahead](src/lookahead.inc) → [Evaluation](src/evaluation.inc) |
| Who presses and who guards the goal? | [Prediction](src/prediction.inc) → [Pressure](src/pressure.inc) → [Coverage](src/coverage.inc) |
| How do ten networks fit in one file? | [Network roles](https://sun-yuliang.github.io/soccer-bot/en.html#models) · [Manifest](models/manifest.json) · [Quantization and packing](tools/weights.py) |
| How do I change a tactic and test it? | [Development and verification](docs/verification.en.md) · [Player kit and training example](kit/README.en.md) · [Rules](kit/RULES.en.md) |

## License and credits

The original code, documentation and v61 weights use the [MIT License](LICENSE). See [license scope](docs/license.en.md). The referee, practice bots, replay viewer and training example come from the [meow-ai-arena](https://github.com/chen-006/meow-ai-arena) player kit and retain the [upstream MIT License](kit/LICENSE). Screenshots and match records document the results. The platform UI, avatars and player names belong to their respective owners.

Use the bot for research and local matches. Before entering the ladder, read the [originality rules](kit/AGENTS.en.md) and submit your own implementation.
