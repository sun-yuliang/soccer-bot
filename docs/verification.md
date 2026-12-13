**中文** · [English](verification.en.md)

[sun soccer](../README.md) / 开发与复验　·　[排位战绩](results.md)　·　[本地选手包](../kit/README.md)

# 重建 v61，重放一场比赛

重建能确认源码和权重是否一致。重放能确认裁判按当时的指令推进，能否得到同样的比分。要回答“换台机器，这个 Bot 还会踢出相同的一脚吗”，需要把每一步交给 Bot 重新决策。

下面的命令从仓库根目录运行。准备 Python 3.10+ 和支持 C++17 的 g++。Windows 可使用 MSYS2 UCRT64，Linux 可使用 GCC。请把编译器及其运行库所在目录加入 `PATH`。在 Linux 上需要与你的 GCC 匹配的标准库开发包和静态链接库。

## 1. 核对单文件发布稿

```sh
python -m pip install -r requirements.txt
python -X utf8 build.py --check
```

[build.py](../build.py) 依次读取 [22 个 C++ 片段](../src/) 和 [10 份权重](../models/manifest.json)，逐个检查权重文件和生成的网络，再把完整结果与 [player.cpp](../player.cpp) 按字节比较。`--check` 不写入发布稿。

| [发布清单](../active-release.json) | v61 的值 |
| --- | --- |
| Unicode 字符 | 262,008，上限 262,144，只剩 136 个 |
| UTF-8 字节 | 570,726，上限 1,048,576 |
| `player.cpp` 的 SHA-256 | `5fcac1d37af72516f80967c77f8332dd58ee3020f2540c7be05730f0166a544f` |
| `kit/soccer.hpp` 的 SHA-256 | `06350f319523a9fcfbbfbe5aab47f9d03f66c1228feeeb374edb2a873ebf76b1` |

SHA-256 是根据文件内容计算的校验值，哪怕只改一个换行符，结果也会变。提交稿用 LF 换行，裁判头文件用 CRLF 换行。[Git 属性](../.gitattributes) 保留两份文件的原始字节。若校验失败，先用 `git diff` 查看格式化工具是否改动了它们。

## 2. 改一处策略，生成自己的版本

从 [Team::act](../src/decision.inc) 找到你想改的分支。譬如想改变进攻时的传球选择，可以先读 [传球落点](../src/passing.inc) 和 [接球后推演](../src/lookahead.inc)。部分片段接续同一个 C++ 类，需按 [PARTS](../build.py) 的顺序拼接才能编译。

```sh
python -X utf8 kit/build.py --init
python -X utf8 build.py --edit --out kit/build/experiment.cpp
python -X utf8 kit/play.py kit/build/experiment.cpp --preflight
python -X utf8 kit/play.py kit/build/experiment.cpp --opp player.cpp --games 2 --seed 71255
```

- 输出路径必须尚未使用。`--edit` 允许修改算法和同形状权重，仍会检查字符和字节上限。去掉 `--edit` 会要求结果和 v61 完全相同。
- 单独成行的 `///` 注释会在打包时删除，其他行去掉行首缩进。原有 `//` 注释、空行和行内空格会保留。`// @model 名称` 标记了网络插入的位置。
- [权重打包器](../tools/weights.py) 把每个输出神经元的权重缩放成 8 位整数，再压缩并写入 C++。清单中 `sha256` 核对原始参数，`packed_sha256` 核对打包后的网络代码。这里能从最终参数重建 v61。[训练示例](../kit/README.md) 使用另一套小网络，不能重现 v61 的完整训练过程。

## 3. 用裁判重放 6 场正式比赛

```sh
python -X utf8 tools/replay.py
```

脚本先核对 [赛果表](../replays/results.csv) 的 97 组换边记录和胜平负统计，再校验 6 份回放原文。随后它临时编译 [校验程序](../tools/replay.cpp)，用 [裁判规则](../kit/soccer.hpp) 和实战中 4 名球员的指令逐步推进，核对 7,200 步的状态、比分与终局摘要。

`results.csv` 每行是一场比赛。`match` 是平台比赛编号，`seed` 是随机种子，`side` 是本队位置。`goals_for` 与 `goals_against` 为本队进球、失球，`digest` 是裁判的终局摘要，`sha256` 对应原始回放文件。`clip` 标有 1 到 6 的比赛附有完整回放，其余 188 场只提供赛果记录。

| 片段 | 比赛原文 | 本队位置 | 终场比分 |
| --- | --- | --- | --- |
| [开球配合](https://sun-yuliang.github.io/soccer-bot/#film-0) | [m_69a988b3c89929ba](../replays/m_69a988b3c89929ba.txt) | 后手 | 13 比 12 |
| [自传接应](https://sun-yuliang.github.io/soccer-bot/#film-1) | [m_b2830813aed9de48](../replays/m_b2830813aed9de48.txt) | 先手 | 8 比 6 |
| [边墙反抢](https://sun-yuliang.github.io/soccer-bot/#film-2) | [m_880e605ba4e7397c](../replays/m_880e605ba4e7397c.txt) | 后手 | 11 比 10 |
| [最后 31 步](https://sun-yuliang.github.io/soccer-bot/#film-3) | [m_7a7e12c63ecaeda4](../replays/m_7a7e12c63ecaeda4.txt) | 后手 | 10 比 10 |
| [被断反例](https://sun-yuliang.github.io/soccer-bot/#film-4) | [m_efa862d84791e18c](../replays/m_efa862d84791e18c.txt) | 后手 | 10 比 12 |
| [控球风险](https://sun-yuliang.github.io/soccer-bot/#film-5) | [m_3aed560f693ecb8e](../replays/m_3aed560f693ecb8e.txt) | 先手 | 6 比 7 |

比分以本队在前。查看整场时，在浏览器打开 [kit/viewer.html](../kit/viewer.html)，拖入表中对应文件。原文的 `S` 行是每步开始时的状态，步数从 0 数到 1,199。第 1,200 步只显示结算结果。详见[回放格式](../kit/REPLAY_FORMAT.md)。

## 4. 找出重算与线上选择不同的时刻

```sh
python -X utf8 tools/replay.py --policy
python -X utf8 tools/replay.py --trace m_3aed560f693ecb8e
```

`--policy` 重算 6 场比赛的动作。参考环境为 UCRT64 GCC 16.2.0，关闭可选搜索的时间截断。7,200 步里有 **7,193 步** 复现了实战中两名球员的完整指令。程序还会将这次的动作校验值与同一计算条件下的参考值比较。不同编译器的浮点运算可能影响后者。

`--trace` 把一整场判断输出为 CSV。用 PowerShell 7 可以只看有差异的步骤。

```powershell
./dev.ps1 trace m_3aed560f693ecb8e | ConvertFrom-Csv | Where-Object match -eq '0'
```

[第 489 步](https://sun-yuliang.github.io/soccer-bot/#film-5-489)，线上踢球向量为 `(-284, -80)`，固定计算量重算选了 `(-115, -192)`。线上每步有时间预算，搜索可能提前停止。每一步重算都从实战状态开始，因此这次差异不会改变下一步的输入。

| 输出列 | 含义 |
| --- | --- |
| `step`、`tag` | 步数与本地程序的分支编号，如 1 为开球，2 为传球，3 为射门，7 为同时争球，25 为接应修正 |
| `match` | 1 表示本队两人的重算指令都与回放一致，0 表示本队至少有一项动作和回放不同 |
| `receiver`、`flight` | 新路线的接球人和预计飞行步数，途中可能改计划 |
| `margin`、`body` | 拦截和身体接触的余量，用来比较路线，不能换算成概率 |
| `recipe` | 最近一次指定的短开球方案编号，−1 表示未指定 |
| `ax0` 至 `msg1` | 每名球员的两维加速度、两维踢球向量和队友消息 |

## PowerShell 7 快捷命令

| 命令 | 用途 |
| --- | --- |
| `./dev.ps1 check` | 只核对 v61 源码与权重 |
| `./dev.ps1 kit` | 编译裁判、三档陪练和训练库 |
| `./dev.ps1 verify` | 先核对 v61，必要时编译套件，再跑两场各 200 步的预检 |
| `./dev.ps1 replay` | 核对赛果并重放 6 场比赛 |
| `./dev.ps1 policy` | 用固定计算量重算这 6 场的指令 |

## 提交改动

将策略修改放在 `src/`，实验稿和回放放在 `kit/build/`。只提交需要复现改动的文件。整理文档时请核对在线和离线链接，附战绩时请给出版本、时间和样本范围。编辑器设置、凭据、训练中间文件和批量原始档案都不随仓库发布。

[返回项目首页](../README.md)　·　[查看网络分工](https://sun-yuliang.github.io/soccer-bot/#models)
