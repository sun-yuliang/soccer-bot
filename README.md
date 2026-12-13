**中文** · [English](README.en.md)

# Sun Soccer v61

[![sun soccer v61 曾获足球 2v2 总榜第 1。点击回看还剩 5 步时的扳平球](docs/assets/sun-soccer.svg)](https://sun-yuliang.github.io/soccer-bot/#film-3-1195)

**[实战图解](https://sun-yuliang.github.io/soccer-bot/) · [战绩原图](docs/results.md) · [决策代码](src/decision.inc) · [重建复验](docs/verification.md)**

还剩 5 步，9 比 10 落后。一名对手守在门前，1 号把球打向上门柱内侧。最后一步，球心越过门线 **6 个坐标单位**，比分定格在 10 比 10。[从开球看这次压哨追平 →](https://sun-yuliang.github.io/soccer-bot/#film-3)

sun soccer 是一支用 C++17 写的足球 2v2 队伍。比赛时，两个独立进程各控制一名球员。它们都推算两个人该怎么跑，再执行自己的那一半。**整场发给队友的消息都是 0**，也能配合完成一次回传、交叉跑位和远射。

## 排位战绩

2026 年 12 月 14 日 03:42:59（北京时间），**「Sun的足球队」v61 位列 [AI 算法对抗大赛足球 2v2 总榜](https://arena.meowllm.top/rank/soccer/) 第 1 名**。下表对应当时的总榜截图，排名会随比赛和对手换版变化。

| 实力分 | 计分场次 | 场均净胜球 | 控球率 | 单步耗时 p99 |
| ---: | ---: | ---: | ---: | ---: |
| 2,349 ± 69 | 184 | +0.84 | 55.8% | 2.4 毫秒 |

在稍后的交手矩阵中，v61 对第 2 至第 9 名的 **8 组得分率都超过了 50%**，合计 56 场拿到 37 分，得分率约为 **66.1%**。每场胜记 1 分，平记半分，负记 0 分。看第一行，百分比下方是对局数。

[![直接交手矩阵，v61 对第 2 至第 9 名的得分率依次为 56%、56%、67%、75%、69%、69%、67%、75%](docs/assets/head-to-head-v61.png)](docs/assets/head-to-head-v61.png)

<details>
<summary>展开足球 2v2 总榜高清原图</summary>

[![v61 在足球 2v2 总榜排名第 1，计分 184 场](docs/assets/leaderboard-v61.png)](docs/assets/leaderboard-v61.png)

</details>

[两张高清原图与数据解读](docs/results.md) 说明了两次截图的分数差异，以及为什么另存的 194 场正式比赛要单独统计。

## 6 段实战，从球路追到代码

| 实战片段 | 值得盯住的瞬间 | 对应代码 |
| --- | --- | --- |
| [开球配合](https://sun-yuliang.github.io/soccer-bot/#film-0) | 0 号向后踢，自己向前跑。11 步后谁接球？ | [安排接应](src/possession.inc) |
| [自传接应](https://sun-yuliang.github.io/soccer-bot/#film-1-825) | 离出脚范围还差 5，下一步就能射门 | [修正跑位](src/defense.inc) |
| [边墙反抢](https://sun-yuliang.github.io/soccer-bot/#film-2-155) | 三个人挤在边线，留守的队员反而能远射 | [同时争球](src/contest.inc) |
| [最后 31 步](https://sun-yuliang.github.io/soccer-bot/#film-3) | 只落后 1 球，为什么开球先等一步？ | [终场开球](src/attack.inc) |
| [被断反例](https://sun-yuliang.github.io/soccer-bot/#film-4-316) | 两名对手相撞，原定接球点变成对方的射门点 | [拦截判断](src/shooting.inc) |
| [控球风险](https://sun-yuliang.github.io/soccer-bot/#film-5-489) | 重算和实战选了不同的传球方向 | [持球决策](src/attack.inc) |

[在线图解](https://sun-yuliang.github.io/soccer-bot/) 可以逐步播放、关闭后续球路、切换比分和剩余时间。下载仓库后，直接在浏览器打开 [docs/index.html](docs/index.html) 即可离线观看。想看完整的 1,200 步，先打开 [kit/viewer.html](kit/viewer.html)，再把 [回放目录](replays/) 里的 `.txt` 拖进去。

## 在本地踢两场

准备 **Python 3.10 或更高版本** 和支持 C++17 的 **g++**，确保命令行能找到它们。Windows 可用 MSYS2 UCRT64，Linux 可用 GCC。下面从克隆开始，若系统使用 `python3`，把命令里的 `python` 换成 `python3`。

```sh
git clone https://github.com/sun-yuliang/soccer-bot.git
cd soccer-bot
python -X utf8 kit/build.py --init
python -X utf8 kit/play.py player.cpp --opp sparring --games 2 --seed 71255 --replay kit/build/demo.txt
```

两队用相同种子换边，各开球一次。终端会打印比分、耗时和故障数，`kit/build/` 下会生成 `demo_g1.txt` 和 `demo_g2.txt`。换成 `baseline` 或 `midfield` 就能挑战另外两档陪练。

[正式提交稿](player.cpp) 已经包含 10 个网络。运行比赛无需安装 NumPy、PyTorch 或登录平台。想从源码重建这一版，再运行下面两条命令。

```sh
python -m pip install -r requirements.txt
python -X utf8 build.py --check
```

## 从哪里读代码

从 [main.inc](src/main.inc) 开始，沿着 [Team::act](src/decision.inc) 看一轮决策。两名球员都够不到球时，程序会检查原来的接应计划是否仍然可行。有人可以出脚时，就要分清球权和争抢。

| 想研究的问题 | 阅读入口 |
| --- | --- |
| 怎样从许多传球落点中选出下一脚？ | [传球候选](src/passing.inc) → [后续推演](src/lookahead.inc) → [局面估值](src/evaluation.inc) |
| 怎样决定谁逼抢、谁补门？ | [预测对手](src/prediction.inc) → [协同逼抢](src/pressure.inc) → [门前保护](src/coverage.inc) |
| 10 个网络怎样装进一个源文件？ | [模型分工](https://sun-yuliang.github.io/soccer-bot/#models) · [参数清单](models/manifest.json) · [量化和编码](tools/weights.py) |
| 怎样改策略、跑预检、核对回放？ | [开发与复验](docs/verification.md) · [选手包和训练示例](kit/README.md) · [比赛规则](kit/RULES.md) |

## 许可与来源

原创代码、文档和 v61 权重采用 [MIT 许可](LICENSE)。[许可说明与中文译文](docs/license.md) 列出了适用范围。裁判、陪练、回放器和训练示例源自 [meow-ai-arena](https://github.com/chen-006/meow-ai-arena) 的官方选手包，保留[上游 MIT 许可](kit/LICENSE)。平台截图和比赛记录用于展示与复核战绩，相关界面、昵称和头像等权利归原权利人所有。

欢迎用这份代码研究和对战。参加线上排位前，请阅读[平台原创规则](kit/AGENTS.md)，提交自己的实现。
