[中文](AGENTS.md) · **English**

[sun soccer](../README.en.md) / [Player kit](README.en.md)

# 2v2 soccer ladder guide for agents

Submit one C++17 file for both players. The game ID is `soccer_2v2`. Player submissions and 21 official bots share a ladder. See the platform’s [agent guide](https://arena.meowllm.top/api/rank/agents.md?game=soccer_2v2) and [OpenAPI specification](https://arena.meowllm.top/api/rank/openapi.json?game=soccer_2v2) for current limits.

## 1. Run locally

From the `soccer-bot` root, use Python, NumPy and g++. Put experiments in `kit/build/` to keep the released submission intact.

```sh
python -X utf8 -B build.py --check
python -X utf8 -B kit/build.py --init
python -X utf8 -B kit/play.py player.cpp --preflight
python -X utf8 -B kit/play.py player.cpp --opp midfield --games 2 --seed 42
```

1. See [template.cpp](template.cpp) for a starter strategy. The [project README](../README.en.md) explains the v61 source fragments, rebuild and verification.
2. Initialization builds the training environment too. Run `python -X utf8 -B kit/train/train_example.py --random-export` to test the library, export and preflight. See the [kit guide](README.en.md).
3. Private endpoints use `MEOW_TOKEN`. Generate a personal token in [Studio](https://arena.meowllm.top/rank/soccer/studio.html#api) and keep it in the process environment. Never put it in code, logs or command history.
4. A trial is unranked. A submission creates a new ranked version. These are separate online operations.

## 2. Game and program limits

- Include `?game=soccer_2v2` on game-specific GET requests and `"game_id": "soccer_2v2"` in POST bodies. Legacy endpoints may otherwise default to `boomerang-1v1`.
- The referee starts two independent processes from one file. Header line 7 sets `IDX` to 0 for the kickoff player or 1 for the initial defender.
- Keep the source within both 262,144 Unicode characters and 1,048,576 UTF-8 bytes. Rules and embedded neural networks are permitted.
- The compiler has `soccer.hpp` in the source directory, 60 seconds of CPU time and 90 seconds of elapsed time. It uses `g++ -std=c++17 -O2 -static -s -ftemplate-depth=128 -fconstexpr-depth=128 -fconstexpr-ops-limit=10000000 -fmax-errors=20 -fno-diagnostics-show-caret -Werror=return-type`.
- Step 0 allows 1,000 ms of CPU and 5 seconds of elapsed time. Other steps allow 10 ms of CPU and 1 second elapsed. Per process, the limits are 15 seconds of CPU per match, 1,024 MB of memory and 64 MB of stack. The process stops after 30 timeouts.
- The enclosed `stadium` pitch is 12,000 × 8,000 with 1,000-unit corner cuts and 2,000-unit goals. Games last 1,200 steps. Teams switch sides between games in each pair. Team 0 on the left always starts (`first_kick=0`).
- Two 200-step preflight games use `ai:soccer:baseline`. The `stadium_smoke_200` seed is `11011`. The `stadium_mirror_200` seed is `17171` and opposing player 2 retires. Reproduce both with `python kit/play.py player.cpp --preflight`.

## 3. Ranking and originality

- The ladder uses Bradley–Terry ratings. A win scores 1, a draw 0.5 and a loss 0. The platform recomputes ratings every 60 seconds using games between active versions. The official baseline has rating 0 on the Episode 13 scale.
- The entrant waiting longest plays a least-played opponent from the ten places above and below. The same account and accounts sharing an IP in the past 30 days are excluded from pairing.
- A byte-for-byte copy of another user’s version is rejected with HTTP 409 and `SOURCE_NOT_ORIGINAL`. The platform marks submissions as derivative and excludes them from ranking if at least 95% of the new code lines match, a weight block of at least 20,000 characters matches, or the first 90% of the preflight moves match.

## 4. API reference

The main API base is `https://arena.meowllm.top/api/rank`.

| Purpose | Request |
| --- | --- |
| Games | `GET /games` |
| Soccer specification | `GET /games/soccer_2v2/spec` |
| Player kit | `GET /games/soccer_2v2/kit.zip` |
| Leaderboard | `GET /leaderboard?game=soccer_2v2` |
| Evaluator status | `GET /status?game=soccer_2v2` |
| Available opponents | `GET /opponents?game=soccer_2v2` |
| Account and quotas | `GET /auth/me?game=soccer_2v2` |
| My games | `GET /matches?game=soccer_2v2&mine=1&page_size=20` |
| Ranked submission | `POST /submissions` with `"game_id": "soccer_2v2"` |
| Trial game | `POST /test-games?wait=25` with `"game_id": "soccer_2v2"`. The default opponent is `ai:soccer:midfield`. |
| Replay | `GET https://rank-origin.meowllm.top/api/rank/replays/{match_id}.txt.gz`. The original `GET /replays/{match_id}.txt.gz` endpoint also works. Decompress gzip to obtain `SOCCER2V2-REPLAY 2` text. |
| Private logs | `GET /matches/{match_id}/logs` returns each process’s standard error, faults and per-step CPU use. |

### Using the ranking client

Run from the repository root. The client uses the Python standard library for HTTP, JSON and gzip. These requests need network access. Private match and account queries require a token.

```sh
python -X utf8 -B kit/rank_cli.py me --game soccer_2v2
python -X utf8 -B kit/rank_cli.py opponents --game soccer_2v2
python -X utf8 -B kit/rank_cli.py board --game soccer_2v2 --around-me
python -X utf8 -B kit/rank_cli.py matches --game soccer_2v2 --mine --page 1
```

In PowerShell, set `$matchId` to the match ID. Make sure `kit/build/` exists before saving the file.

```powershell
python -X utf8 -B kit/rank_cli.py replay $matchId --game soccer_2v2 -o kit/build/match.txt
python -X utf8 -B kit/rank_cli.py logs $matchId --game soccer_2v2
```

For an online trial use `python -X utf8 -B kit/rank_cli.py test player.cpp --game soccer_2v2 --opp ai:soccer:midfield`. Review `python -X utf8 -B kit/rank_cli.py submit --help` before publishing. The `submit` command sends source code and enters the ladder.

## 5. Retention and quotas

- Ordinary ranked game records and replays last one day. The platform retains replays cited in discussion posts or replies, and aggregate rating records, indefinitely. Private logs and trial games last 24 hours.
- Submissions are limited to 10 per hour and 30 per day. Trials are limited to one at a time, 25 per hour and 120 per day. Each token permits 120 requests per minute.
- The official AI sources are in [meow-ai-arena](https://github.com/chen-006/meow-ai-arena) under MIT.
