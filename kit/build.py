"""Build the referee, sparring bots and training library for Windows or Linux.

Run from the soccer-bot repository root:
  python -X utf8 -B kit/build.py --init
  python -X utf8 -B kit/build.py player.cpp
  python -X utf8 -B kit/build.py kit/template.cpp -o kit/build/template-bot
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
BUILD_DIR = HERE / "build"
WINDOWS = sys.platform == "win32"
EXE_SUFFIX = ".exe" if WINDOWS else ""
ENV_LIB = BUILD_DIR / ("soccer_env.dll" if WINDOWS else "soccer_env.so")


def load_config() -> dict:
    cfg_path = HERE / "config.json"
    if cfg_path.is_file():
        return json.loads(cfg_path.read_text(encoding="utf-8"))
    return {
        "compile_flags": ["-std=c++17", "-O2", "-static", "-s", "-Werror=return-type"],
        "levels": ["baseline", "midfield", "sparring"],
        "limits": {"max_source_chars": 262144, "max_source_bytes": 1048576},
    }


def effective_flags(cfg: dict) -> list[str]:
    flags = list(cfg.get("compile_flags") or ["-std=c++17", "-O2"])
    # Frozen submissions rely on transitive assert declarations absent in MinGW.
    flags.extend(["-include", "cassert"])
    return flags


def check_source_limits(src_path: Path, cfg: dict) -> None:
    raw = src_path.read_bytes()
    if b"\0" in raw:
        raise SystemExit(f"源码包含非法 NUL 字节：{src_path}")
    try:
        text = raw.decode("utf-8")
    except UnicodeDecodeError as exc:
        raise SystemExit(f"源码必须是有效的 UTF-8 编码：{exc}") from None
    lim = cfg.get("limits") or {}
    max_chars = int(lim.get("max_source_chars", 262144))
    max_bytes = int(lim.get("max_source_bytes", 1048576))
    if len(text) > max_chars:
        raise SystemExit(f"源码字符数超限：{len(text):,} > {max_chars:,}（多了 {len(text) - max_chars:,} 个字符）")
    if len(raw) > max_bytes:
        raise SystemExit(f"源码字节数超限：{len(raw):,} > {max_bytes:,} 字节")


def compile_cpp(src: Path, out: Path, flags: list[str], *, check_limits: bool = True, cfg: dict | None = None) -> Path:
    if not src.is_file():
        raise SystemExit(f"找不到源文件：{src}")
    if check_limits and cfg is not None:
        check_source_limits(src, cfg)
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = ["g++", *flags, f"-I{HERE}", str(src), "-o", str(out)]
    r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        if r.stderr:
            sys.stderr.write(r.stderr)
        raise SystemExit(f"编译失败（退出码 {r.returncode}）：{' '.join(cmd)}")
    return out


def build_soccer_env() -> Path:
    src = HERE / "train" / "envlib.cpp"
    out = ENV_LIB
    out.parent.mkdir(parents=True, exist_ok=True)
    base_flags = ["-std=c++17", "-O2", "-shared", "-static" if WINDOWS else "-fPIC", "-s"]
    inc_flags = [f"-I{HERE}", f"-I{HERE / 'train'}"]
    # Prefer OpenMP and allow a serial fallback when the runtime is unavailable.
    for extra in (["-fopenmp"], []):
        cmd = ["g++", *base_flags, *extra, *inc_flags, str(src), "-o", str(out)]
        r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
        if r.returncode == 0:
            return out
        last_err = r.stderr
        last_cmd = cmd
    if last_err:
        sys.stderr.write(last_err)
    raise SystemExit(f"编译训练环境失败：{' '.join(last_cmd)}")


def init_kit(cfg: dict) -> None:
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    arena_src = HERE / "arena_soccer.cpp"
    arena_out = BUILD_DIR / f"arena_soccer{EXE_SUFFIX}"
    levels = list(cfg.get("levels") or ["baseline", "midfield", "sparring"])
    has_env = (HERE / "train" / "envlib.cpp").is_file()
    total_steps = 1 + len(levels) + (1 if has_env else 0)
    print(f"[1/{total_steps}] 编译本地裁判 {arena_src.name} -> {arena_out.relative_to(HERE)} ...", flush=True)
    compile_cpp(arena_src, arena_out, ["-std=c++17", "-O2"], check_limits=False)

    flags = effective_flags(cfg)
    for idx, lv in enumerate(levels, start=2):
        src = HERE / "sparring" / f"{lv}.cpp"
        out = BUILD_DIR / f"{lv}{EXE_SUFFIX}"
        print(f"[{idx}/{total_steps}] 编译官方陪练 {lv} -> {out.relative_to(HERE)} ...", flush=True)
        compile_cpp(src, out, flags, check_limits=False)

    if has_env:
        print(f"[{total_steps}/{total_steps}] 编译高速批量训练环境 train/envlib.cpp -> {ENV_LIB.relative_to(HERE)} ...", flush=True)
        build_soccer_env()

    print("初始化完成。可在 soccer-bot 根目录运行以下命令。", flush=True)
    print("  python -X utf8 -B kit/play.py player.cpp --opp baseline --replay kit/build/out.txt", flush=True)
    if has_env:
        print("  python -X utf8 -B kit/train/train_example.py --random-export --out kit/build/player_nn.cpp", flush=True)


def main() -> int:
    parser = argparse.ArgumentParser(description="2v2 足球选手包构建脚本")
    parser.add_argument("source", nargs="?", help="要编译的 C++17 源码文件（如 player.cpp）")
    parser.add_argument("--init", action="store_true", help="首次使用：编译本地裁判与三档陪练")
    parser.add_argument("-o", "--out", help="指定输出可执行文件路径")
    args = parser.parse_args()

    cfg = load_config()
    if args.init:
        init_kit(cfg)
        if not args.source:
            return 0

    if not args.source:
        parser.print_help()
        print("\n首次使用请在 soccer-bot 根目录运行 python kit/build.py --init。")
        return 1

    src = Path(args.source).resolve()
    out = Path(args.out).resolve() if args.out else (BUILD_DIR / f"{src.stem}{EXE_SUFFIX}")
    compile_cpp(src, out, effective_flags(cfg), check_limits=True, cfg=cfg)
    print(f"编译通过：{out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
