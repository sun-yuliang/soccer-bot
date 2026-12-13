[中文](results.md) · **English**

[sun soccer](../README.en.md) / Ladder results · [Watch the plays](https://sun-yuliang.github.io/soccer-bot/en.html#film) · [Verify the replays](verification.en.md)

# How did v61 fare against the next eight teams?

Playing as “Sun的足球队” (Sun’s team), v61 reached first place on the [2v2 soccer ladder](https://arena.meowllm.top/rank/soccer/). The closest matchups were against the teams in second and third place. In each matchup, v61 earned 4.5 points in eight games, about 56%. Against ranks 2 through 9 combined, **v61 earned 37 of 56 possible points, or 66.1%**.

Both screenshots come from the official ladder on December 14, 2026. The capture times below come from the original filenames and use Beijing time (UTC+8). Click either image for the full resolution.

## 03:42:59 · 2v2 leaderboard

[![First place, with a 2,349 ± 69 rating across 184 rated games](assets/leaderboard-v61.png)](assets/leaderboard-v61.png)

| Metric | Value | Interpretation |
| --- | ---: | --- |
| Rating | 2,349 ± 69 | The platform estimates strength from head-to-head results. The number after ± is its reported uncertainty. |
| Rated games | 184 | Games eligible at this moment |
| Goal difference per game | +0.84 | Goals scored and conceded are separately rounded to 5.9 and 5.0 per game. |
| Possession | 55.8% | The share of possession reported on the ladder |
| Step time | 2.4 ms at p99 | About 99% of steps took at most 2.4 ms. The slowest took 4.2 ms. |

The runner-up was rated 2,270 ± 65, a gap of 79 points. The uncertainty ranges overlap. The screenshot establishes the order at that moment.

## 03:43:24 · Head-to-head matrix

[![The first row gives v61’s point share and match count against each of eight opponents](assets/head-to-head-v61.png)](assets/head-to-head-v61.png)

The team was still first, now shown at **2,353**. The two screenshots were taken 25 seconds apart. Each retains the figure it displayed. The table follows the first row of the matrix from left to right.

| Opponent rank | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Games | 8 | 8 | 6 | 6 | 8 | 8 | 6 | 6 |
| Point share shown | 56% | 56% | 67% | 75% | 69% | 69% | 67% | 75% |
| Points earned | 4.5 | 4.5 | 4 | 4.5 | 5.5 | 5.5 | 4 | 4.5 |

A win earns 1 point, a draw 0.5 and a loss 0. With only six or eight games per opponent, the half-point increments let us recover the points from the rounded percentages. For example, 5.5 points in eight games is 68.75%, displayed as 69%. The eight matchups sum to 37 points in 56 games. Several win, draw and loss combinations can yield the same points.

Changing one draw to a win in an eight-game matchup would raise the point share by 6.25 percentage points. Keep that small sample in mind.

## December 13 · 97 pairs with sides reversed

The [match results](../replays/results.csv) cover 194 ranked games recorded between 21:26 and 23:08 on December 13, 2026. Each pair uses the same seed and opponent, with the teams changing sides. Team A kicks off first. Team B receives the opening attack.

| Our side | Games | Wins | Draws | Losses | Goals for | Goals against | Point share |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| A · First kickoff | 97 | 78 | 18 | 1 | 477 | 356 | 89.7% |
| B · Defending first | 97 | 28 | 61 | 8 | 762 | 670 | 60.3% |
| Total | 194 | 106 | 79 | 9 | 1,239 | 1,026 | 75.0% |

The bot scored more goals on side B yet drew more often there. On side A it lost just once in 97 games. [Compare the two distributions →](https://sun-yuliang.github.io/soccer-bot/en.html#evidence)

The leaderboard counts games between currently active versions. Older games can drop out as opponents update, and new games join the sample. The **194 archived games, 184 rated games and 56 head-to-head games** have different scopes. Adding them would double-count games, and subtracting them cannot tell us how many games dropped out.

[Check all 194 results and replay six full games with the referee →](verification.en.md)
