"""Train or export a small example policy independently of the released bot.

Run from the soccer-bot repository root:
    python -X utf8 -B kit/build.py --init
    python -X utf8 -B kit/train/train_example.py --random-export
    python -X utf8 -B kit/train/train_example.py --minutes 2 --games 32 --threads 4

The default example uses 48 features, two hidden layers and 58 discrete action scores.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import time
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
KIT = HERE.parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

from pack_tensors import export_source  # noqa: E402
from soccer_env import N_KICK, N_MOVE, OBS_DIM, SoccerEnv  # noqa: E402

TEMPLATE = HERE / "infer_template.cpp"
NNFEAT_TEXT = (
    (HERE / "nnfeat.hpp")
    .read_text(encoding="utf-8")
    .replace("#pragma once", "")
    .replace('#include "soccer.hpp"', "")
)


def evaluate_numpy(act_fn, opps=("roles", "baseline"), seeds: int = 2, threads: int = 4) -> dict:
    """在内置环境里用确定性策略快速评测（无需起子进程，比裁判快 50 倍以上）。"""
    out = {}
    for opp in opps:
        env = SoccerEnv(n_games=seeds * 2, seed=1001, threads=threads)
        for g in range(seeds * 2):
            env.set_opp(g, opp, immediate=False)
            env.reset(g, 1000 + g // 2, g & 1)
        w = d = l = gf = ga = 0
        for _ in range(1200):
            obs = env.obs()[:, :2]
            act = np.zeros((env.n, 4, 2), np.int32)
            act[:, :2] = act_fn(obs)
            _, done, score = env.step(act)
            if done.any():
                for g in np.where(done > 0)[0]:
                    sa, sb = int(score[g, 0]), int(score[g, 1])
                    gf += sa
                    ga += sb
                    if sa > sb:
                        w += 1
                    elif sa < sb:
                        l += 1
                    else:
                        d += 1
        env.close()
        out[opp] = {"w": w, "d": d, "l": l, "gf": gf, "ga": ga}
    return out


def export_player(tensors: dict[str, np.ndarray], out_cpp: Path, enc: str = "i8") -> int:
    n_chars = export_source(
        TEMPLATE,
        tensors,
        out_cpp,
        enc=enc,
        replace={"//@@NNFEAT@@": NNFEAT_TEXT},
    )
    np.savez(out_cpp.with_suffix(".npz"), **tensors)
    return n_chars


def run_random_export(out_cpp: Path, hidden: int, threads: int, enc: str) -> dict[str, np.ndarray]:
    """仅用 numpy 验证 SoccerEnv 采样 + 权重打包导出，方便未装 PyTorch 时快速冒烟。"""
    rng = np.random.default_rng(42)
    env = SoccerEnv(n_games=4, seed=1, threads=threads)
    for g in range(4):
        env.set_opp(g, "baseline")
    obs = env.obs()
    act = np.zeros((4, 4, 2), np.int32)
    act[:, :, 0] = rng.integers(0, N_MOVE, size=(4, 4), dtype=np.int32)
    act[:, :, 1] = rng.integers(0, N_KICK, size=(4, 4), dtype=np.int32)
    rew, done, _ = env.step(act)
    env.close()
    print(f"[冒烟] SoccerEnv 运行正常：obs={obs.shape}, rew={rew.shape}, done={done.shape}", flush=True)
    return {
        "l0.w": (rng.standard_normal((hidden, OBS_DIM)) * 0.05).astype(np.float32),
        "l0.b": np.zeros(hidden, dtype=np.float32),
        "l1.w": (rng.standard_normal((hidden, hidden)) * 0.05).astype(np.float32),
        "l1.b": np.zeros(hidden, dtype=np.float32),
        "l2.w": (rng.standard_normal((N_MOVE + N_KICK, hidden)) * 0.05).astype(np.float32),
        "l2.b": np.zeros(N_MOVE + N_KICK, dtype=np.float32),
    }


def run_ppo_train(args) -> tuple[dict[str, np.ndarray], object]:
    try:
        import torch
        import torch.nn as nn
    except ImportError as exc:
        raise SystemExit(
            "当前解释器找不到 PyTorch。可用 python -m pip show torch 检查环境，"
            "或加上 `--random-export` 用 NumPy 测试环境和打包流程。"
        ) from exc

    torch.set_num_threads(args.threads)
    hid = args.hidden
    pi = nn.Sequential(
        nn.Linear(OBS_DIM, hid), nn.Tanh(),
        nn.Linear(hid, hid), nn.Tanh(),
        nn.Linear(hid, N_MOVE + N_KICK),
    )
    vf = nn.Sequential(
        nn.Linear(OBS_DIM, hid), nn.Tanh(),
        nn.Linear(hid, hid), nn.Tanh(),
        nn.Linear(hid, 1),
    )
    opt = torch.optim.Adam(list(pi.parameters()) + list(vf.parameters()), lr=3e-4)

    def dists(x):
        z = pi(x)
        return (
            torch.distributions.Categorical(logits=z[:, :N_MOVE]),
            torch.distributions.Categorical(logits=z[:, N_MOVE:]),
        )

    n_games, horizon = args.games, 128
    env = SoccerEnv(n_games=n_games, seed=1, threads=args.threads)
    for g in range(n_games):
        env.set_opp(g, args.opp)

    t0 = time.time()
    obs = env.obs()[:, :2]
    it = 0
    while time.time() - t0 < args.minutes * 60:
        O, A, LP, V, R, D = [], [], [], [], [], []
        goals = [0, 0]
        with torch.no_grad():
            for _ in range(horizon):
                x = torch.from_numpy(obs.reshape(-1, OBS_DIM))
                dm, dk = dists(x)
                am, ak = dm.sample(), dk.sample()
                act = np.zeros((n_games, 4, 2), np.int32)
                act[:, :2] = torch.stack([am, ak], -1).numpy().reshape(n_games, 2, 2)
                rew, done, _ = env.step(act)
                obs2 = env.obs()[:, :2]
                closer = np.clip(obs[..., 26] - obs2[..., 26], -0.1, 0.1) * (rew[:, :2, 0] == 0)
                r = rew[:, :2, 0] + rew[:, :2, 1] + 0.3 * closer
                goals[0] += int((rew[:, 0, 0] > 0).sum())
                goals[1] += int((rew[:, 0, 0] < 0).sum())
                O.append(x)
                A.append(torch.stack([am, ak], -1))
                LP.append(dm.log_prob(am) + dk.log_prob(ak))
                V.append(vf(x).squeeze(-1))
                R.append(torch.from_numpy(r.reshape(-1).astype(np.float32)))
                D.append(torch.from_numpy(np.repeat(done, 2).astype(np.float32)))
                obs = obs2
            last_v = vf(torch.from_numpy(obs.reshape(-1, OBS_DIM))).squeeze(-1)

        adv, gae = [], torch.zeros_like(last_v)
        for t in reversed(range(horizon)):
            nv = last_v if t == horizon - 1 else V[t + 1]
            delta = R[t] + 0.99 * nv * (1 - D[t]) - V[t]
            gae = delta + 0.99 * 0.95 * (1 - D[t]) * gae
            adv.insert(0, gae)
        O_t, A_t, LP_t = torch.cat(O), torch.cat(A), torch.cat(LP)
        ADV = torch.cat(adv)
        RET = ADV + torch.cat(V)
        ADV = (ADV - ADV.mean()) / (ADV.std() + 1e-8)

        for _ in range(3):
            for idx in torch.randperm(len(O_t)).split(4096):
                dm, dk = dists(O_t[idx])
                ratio = torch.exp(dm.log_prob(A_t[idx, 0]) + dk.log_prob(A_t[idx, 1]) - LP_t[idx])
                loss = -torch.min(ratio * ADV[idx], ratio.clamp(0.8, 1.2) * ADV[idx]).mean()
                loss = loss + 0.5 * ((vf(O_t[idx]).squeeze(-1) - RET[idx]) ** 2).mean()
                loss = loss - 0.01 * (dm.entropy() + dk.entropy()).mean()
                opt.zero_grad()
                loss.backward()
                opt.step()

        it += 1
        if it % 5 == 0:
            print(f"{(time.time() - t0) / 60:5.1f} 分钟  第 {it} 轮  进球 {goals[0]} 失球 {goals[1]}", flush=True)
    env.close()

    lin = [m for m in pi if isinstance(m, nn.Linear)]
    tensors = {}
    for i, m in enumerate(lin):
        tensors[f"l{i}.w"] = m.weight.detach().numpy().copy()
        tensors[f"l{i}.b"] = m.bias.detach().numpy().copy()

    def act_fn(x):
        with torch.no_grad():
            z = pi(torch.from_numpy(np.ascontiguousarray(x, np.float32).reshape(-1, OBS_DIM))).numpy()
        return np.stack([z[:, :N_MOVE].argmax(1), z[:, N_MOVE:].argmax(1)], -1).reshape(x.shape[0], 2, 2)

    return tensors, act_fn


def main() -> int:
    ap = argparse.ArgumentParser(description="2v2 足球最小训练与权重打包示例")
    ap.add_argument("--minutes", type=float, default=1.0, help="训练时长（分钟，默认 1.0）")
    ap.add_argument("--games", type=int, default=32, help="并行局数（默认 32）")
    ap.add_argument("--threads", type=int, default=4, help="CPU 线程数（默认 4）")
    ap.add_argument("--hidden", type=int, default=128, help="MLP 隐藏层宽度（默认 128）")
    ap.add_argument("--opp", default="roles", choices=("roles", "baseline", "midfield", "sparring"), help="训练对手（默认 roles）")
    ap.add_argument("--enc", default="i8", choices=("i8", "f16", "f32"), help="权重打包量化格式（默认 i8）")
    ap.add_argument("--out", default=str(KIT / "build" / "player_nn.cpp"), help="导出的单文件 C++ 源码路径")
    ap.add_argument("--random-export", action="store_true", help="跳过训练，仅用 numpy 随机权重验证环境与打包链路")
    ap.add_argument("--no-preflight", action="store_true", help="导出后不自动运行 play.py --preflight")
    args = ap.parse_args()

    out_cpp = Path(args.out).resolve()
    if out_cpp == (KIT.parent / "player.cpp").resolve():
        ap.error("这是 v61 发布稿。请把训练示例导出到 kit/build/ 下。")
    if args.random_export:
        tensors = run_random_export(out_cpp, args.hidden, args.threads, args.enc)
        act_fn = None
    else:
        tensors, act_fn = run_ppo_train(args)

    n_chars = export_player(tensors, out_cpp, enc=args.enc)
    print(f"已导出 {out_cpp}（{n_chars:,} 字符）与 {out_cpp.with_suffix('.npz')}", flush=True)

    if act_fn is not None:
        for opp, r in evaluate_numpy(act_fn, opps=("roles", "baseline"), seeds=2, threads=args.threads).items():
            print(f"快速评测对 {opp}：{r['w']} 胜 {r['d']} 平 {r['l']} 负（比分 {r['gf']}:{r['ga']}）", flush=True)

    if not args.no_preflight:
        rc = subprocess.run(
            [sys.executable, "-X", "utf8", "-B", str(KIT / "play.py"), str(out_cpp), "--preflight"],
            cwd=KIT,
        ).returncode
        print("play.py --preflight 通过" if rc == 0 else f"play.py --preflight 未通过（退出码 {rc}）", flush=True)
        return rc
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
