[中文](RULES.md) · **English**

[sun soccer](../README.en.md) / [Player kit](README.en.md)

# Ranked 2v2 soccer rules and protocol

Two teams of two players play 1,200 steps on an enclosed pitch with clipped corners. The team with more goals wins. Equal scores produce a draw.

[**soccer.hpp**](soccer.hpp) is the reference implementation used by the referee. You can `#include "soccer.hpp"` to predict trajectories or simulate game states using the same integer arithmetic.

## 1. Ranked games

- Submit **one C++17 source file**. The referee starts two independent processes. On header line 7, `IDX` identifies player 0 (forward and kickoff) or player 1 (initial defender).
- The maximum is **262,144 Unicode characters** and **1 MiB of UTF-8 bytes**. Rules, search and neural networks with embedded weights are allowed.
- Each pair of games uses the same seed. Teams swap sides. The team on the left always kicks off first, so each team starts once.

## 2. Pitch and physics

The engine uses 64-bit integer coordinates. The origin is the top left, x increases rightward and y increases downward. **Each player sees its team attacking to the right.** Your goal is at `x = 0` and the opposing goal is at `x = 12000`.

| Parameter | Value |
| --- | --- |
| Pitch | `W × H = 12000 × 8000`. Each corner has a 45° wall cutting off 1,000 units along each edge. |
| Goals | Centered openings in the left and right walls, width `2000` with `y ∈ [3000, 5000]` |
| Radii | Players `300`, ball `150` |
| Acceleration | `ACC_MAX = 40`. The integer function `clamp_len` shortens longer vectors. |
| Friction | Player velocity × 9/10, ball velocity × 97/100, both rounded toward zero |
| Kicks | A nonzero kick works at center distance ≤ `500` with `CD == 0`. Its vector sets the ball velocity, capped at `800`. For simultaneous kicks the engine caps each vector, sums them and caps the result. Cooldown becomes `5` and does not decrease at the end of that step. |
| Restitution | Ball to wall `4/5`, ball to player `1/2`, player to player `1/2` |
| Duration and stalls | `1200` steps. After `300` consecutive steps without a valid kick, the same team kicks off again. |
| Messages | Each command includes `MSG ∈ [0, 255]`. Only the teammate sees it, on the next step. |

The referee collects all four commands, applies kicks, accelerates players and moves everyone. It resolves player collisions simultaneously, then player–wall contacts, simultaneous ball–player contacts, goals and ball–wall contacts. Finally, it applies friction and cooldowns, advances the step and handles restarts. All physics use integer arithmetic.

## 3. Standard input and output

The opening header has seven lines.

```text
SOCCER2V2 1
12000 8000 2000 1000 300 150
40 9 10 97 100
800 500 5
4 5 1 2 1 2
1200 300 255
IDX STEP_MS FIRST_MS
```

The referee sends six lines per step, starting at `t = 0`. The annotations show the order of the players.

```text
T LEFT MY_SCORE OPP_SCORE MATE_MSG
BX BY BVX BVY
X Y VX VY CD     # self
X Y VX VY CD     # teammate
X Y VX VY CD     # opponent 0
X Y VX VY CD     # opponent 1
```

Reply with one line of exactly five integers, `AX AY KX KY MSG`, each of absolute value at most 10⁹. Flush standard output on every step. Send diagnostics to `std::cerr` and exit at end of input.

## 4. Budgets and faults

| Limit | Behavior |
| --- | --- |
| CPU per step | **10 ms**, or **1,000 ms** on step 0. A timeout substitutes `0 0 0 0 0`. At **30 timeouts** the process stops (`timeout_limit`). |
| Elapsed time | **1 s** per step, **5 s** on step 0. Exceeding the limit stops that process (`lost`). |
| Total CPU | **15 s** per process per match (`match_cpu_limit`) |
| Memory and stack | **1,024 MB** of memory and **64 MB** of stack per process |
| Invalid output | A line with the wrong number of integers, a magnitude above 10⁹ or more than 1,000 bytes produces `0 0 0 0 0`. Empty lines are ignored. |
| Excess output | More than 8 MB of standard output in one match stops the process (`output_limit`). |
| After a process exits | The referee supplies zeros for that player until the 1,200 steps are complete. |
| Online isolation | The Linux referee uses bubblewrap and cgroup v2. Players have no network access and cannot write files or access other processes or their files. |
