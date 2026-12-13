[中文](REPLAY_FORMAT.md) · **English**

[sun soccer](../README.en.md) / [Player kit](README.en.md)

# SOCCER2V2-REPLAY 2 file format

Each replay is a UTF-8 text file. The online endpoint `/api/rank/replays/{match_id}.txt.gz` serves a gzip-compressed copy. A typical match is 200–300 KB as plain text or 35–55 KB compressed. Drag the decompressed text file into the local [viewer](viewer.html) to watch it offline. Select **English** in the header.

## Example

```text
SOCCER2V2-REPLAY 2
CFG W=12000 H=8000 GOAL=2000 ... MSG_MAX=255
SEED 5
FIRST_KICK 0
PLAYER 0 A 1 teamA
PLAYER 1 A 2 teamA
PLAYER 2 B 1 teamB
PLAYER 3 B 2 teamB
LIMITS 10.000 1000.000
STEPS 1200
EV 0 kickoff 0 6000 3547
S 0 0 0 6000 3547 0 0 5500 3547 0 0 0 2000 3670 0 0 0 7500 3990 0 0 0 10000 3670 0 0 0
0 | 40 0 -265 -141 0 | -39 9 0 0 0 | 38 -11 0 0 0 | -39 9 0 0 0
EV 0 kick 0 -265 -141 -265 -141 1
...
EV 53 goal 0 1 1 0 2
EV 54 kickoff 1 6000 3627
F 12 3 timeout timeout
...
S 1200 10 4 ...
END 10 4 c6c0adf235065b3c
```

## Record types

- `S <t> <scoreA> <scoreB> <bx> <by> <bvx> <bvy> <p0_x y vx vy cd> <p1...> <p2...> <p3...>` records the state at the start of step `t`.
- `<t> | <ax ay kx ky msg> | ... | ... | ...` contains the four validated actions, in player order 0=A1, 1=A2, 2=B1 and 3=B2. Each action uses that player’s own attacking perspective.
- `EV <t> kickoff <team> <bx> <by>` marks a kickoff.
- `EV <t> kick <player> <kx> <ky> <nvx> <nvy> <n_kickers>` records a valid kick in pitch coordinates, the new ball velocity and the number of kickers.
- `EV <t> goal <team> <last_touch> <scoreA> <scoreB> <touch_mask>` records a goal. The `last_touch` field identifies a unique last player or is `-1`. The bit mask identifies all players who made the final contact.
- `EV <t> stall <steps>` restarts play after 300 steps without a valid kick.
- `F <t> <player> <kind> <detail>` reports a public fault. Kinds include `timeout`, `invalid`, `crash`, `lost`, `timeout_limit`, `output_limit`, `match_cpu_limit` and `oom`.
- `END <scoreA> <scoreB> <digest16hex>` gives the final score and the first 16 hexadecimal characters of the SHA-1 state digest.
