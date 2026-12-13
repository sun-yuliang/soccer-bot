**中文** · [English](README.en.md)

[sun soccer](../README.md) / 本地选手包　·　[比赛规则](RULES.md)　·　[回放格式](REPLAY_FORMAT.md)

# 用本地裁判踢一场球

这个目录包含 [meow-ai-arena](https://github.com/chen-006/meow-ai-arena) 官方选手包的裁判、三档陪练、回放器和训练示例。这里的构建脚本适配 Windows 和 Linux，规则来自随 v61 发布的 [soccer.hpp](soccer.hpp)。使用 [上游 MIT 许可](LICENSE)。

## 先编译，再对战

在 `soccer-bot` 根目录执行。需要 Python 3.10+ 和支持 C++17 的 g++。运行已打包的 Bot 只用到 Python 标准库。

```sh
python -X utf8 kit/build.py --init
python -X utf8 kit/play.py player.cpp --preflight
python -X utf8 kit/play.py player.cpp --opp midfield --games 2 --seed 42 --replay kit/build/demo.txt
```

预检会运行两场各 200 步的短局，第二局模拟一名对手退场。看到两行 `PASS` 即通过。最后一条命令让同一对手和本队各开球一次，生成 `demo_g1.txt` 和 `demo_g2.txt`。在浏览器打开 [viewer.html](viewer.html)，把任一文件拖进去即可回看。

| 任务 | 从仓库根目录运行 |
| --- | --- |
| 单独编译 v61 | `python -X utf8 kit/build.py player.cpp` |
| 用规则模板对战基准队 | `python -X utf8 kit/play.py kit/template.cpp --opp baseline` |
| 以后手挑战最强陪练 | `python -X utf8 kit/play.py player.cpp --opp sparring --swap` |
| 核对收录的 6 场排位赛 | `python -X utf8 tools/replay.py` |

[构建脚本](build.py) 把裁判、陪练和训练库写到 `kit/build/`。Windows 的可执行文件以 `.exe` 结尾，训练库为 `soccer_env.dll`，Linux 的训练库为 `soccer_env.so`。[对战脚本](play.py) 按选手源码、裁判头文件和编译参数缓存选手程序。更换编译器后请清理旧缓存并重新初始化。

本地对战会直接运行选手程序，请只运行信任的源码和可执行文件。

## 验证训练环境

先运行上面的初始化命令。用 NumPy 生成一组随机参数，验证能否调用 [训练环境](train/soccer_env.py)、导出示例程序并参加预检。

```sh
python -m pip install -r requirements.txt
python -X utf8 kit/train/train_example.py --random-export
python -X utf8 kit/train/pack_tensors.py --weights kit/build/player_nn.npz --out kit/build/sample.cpp --enc i8 --inline-nnfeat
```

如果已安装 PyTorch，可以运行一个短时强化学习示例。它通过模拟比赛，根据奖励调整跑位和出脚。

```sh
python -X utf8 kit/train/train_example.py --minutes 2 --games 32 --threads 4 --out kit/build/practice.cpp
```

[示例网络](train/train_example.py) 使用 48 个预设特征，配套使用 [打包器](train/pack_tensors.py) 和 [推理模板](train/infer_template.cpp)。v61 的 10 个网络有自己的 [参数清单](../models/manifest.json) 和 [打包器](../tools/weights.py)。重建 v61 只需最终权重，详见[开发与复验](../docs/verification.md)。

## 线上接口

本地运行无需账号。`python -X utf8 kit/rank_cli.py --help` 可离线查看 [客户端](rank_cli.py) 的命令。访问私有接口时，从当前进程的 `MEOW_TOKEN` 环境变量读取凭据，请勿写入仓库或日志。

试打和提交都会调用线上服务。提交会创建正式出战版本，请先核对[原创规则和接口说明](AGENTS.md)。
