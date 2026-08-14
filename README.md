# Study Audio — A1~A5 算法自实现

用最小成本把专业音频链路上的 **5 个纯 C 算法** 从零跑通：合成 → L24 编解码 → 皮尔逊相关 → 过零测频 → 幅值归一化。

目标不是写进产品，而是建立「能讲清原理、能改参数、能对着测试 debug」的完整感觉。全部是可移植 CPU 数值计算，**不需要开发板**；x86 Linux 与 RK3588（arm64）结果逐比特一致。

详细周计划见 [`00-A1-A5-start-plan.md`](00-A1-A5-start-plan.md)。

## 进度

| 模块 | 内容 | 状态 |
|------|------|------|
| A1 `a1_synth` | 双声道正弦合成（48 kHz / 1 kHz / int32） | 已通过 |
| A2 `a2_l24` | L24 大端 24-bit 打包与符号扩展 | 已通过 |
| A3 `a3_pearson` | 通道对皮尔逊 `r`（同相 / 45° / 90° / 反相） | 已通过 |
| A4 `a4_zcr` | 负向过零测频 | 进行中 |
| A5 `a5_norm` | 峰值自适应 + 映射到 [-1, 1]（留 20% 余量） | 未开始 |

串起来后对应「音频 → 算法 → 渲染」的前半段：

```
synth(1kHz) → L24 roundtrip → pearson r → zcr f → norm peak
```

## 快速开始

依赖：`gcc`、`make`（Ubuntu: `sudo apt install build-essential`）。画图可选 `python3` + `matplotlib`。

```bash
cd Start
make test          # 依次跑已接入的模块验收
```

只跑某一个：

```bash
make -C a1_synth test
make -C a2_l24 test
make -C a3_pearson test
make -C a4_zcr test
```

A1 / A3 波形与利萨图：

```bash
make -C a1_synth plot     # 生成 stereo.png
python3 a3_pearson/plot.py
```

## 目录

```
Study_audio/
├── README.md
├── 00-A1-A5-start-plan.md   # 执行计划（原理 / 验收 / 变体）
└── Start/
    ├── Makefile             # 顶层 make && make test
    ├── common/              # dump 波形、简易断言
    ├── a1_synth/            # 正弦合成
    ├── a2_l24/              # L24 encode / decode
    ├── a3_pearson/          # 皮尔逊相关系数
    ├── a4_zcr/              # 过零测频
    └── a5_norm/             # 归一化（待做）
```

每个子目录独立 `make`，一个模块没通不影响其它模块编译。

## 模块说明

**A1 合成** — `synth_sin(out, n, fs, f, phase, amp)`  
`sample[i] = amp * sin(2π · f/fs · i + phase)`。默认 0.1 s @ 48 kHz = 4800 点，幅度 `0x7FFFFF`（给 A2 的 24-bit 满幅铺路）。`phase` 给 A3 复用。

**A2 L24** — 每样本 3 字节大端 `[b2 b1 b0]`。  
decode 必须符号扩展，否则 `0xFFFFFF` 会变成 16777215 而不是 `-1`。encode 取低 24 位再拆开，正负同一条路径。

**A3 皮尔逊** — 两路中心化后的余弦相关：

```
r = Σ((x−x̄)(y−ȳ)) / sqrt( Σ(x−x̄)² · Σ(y−ȳ)² )
```

同频正弦时 `r ≈ cos(相位差)`：0° → +1，45° → +0.707，90° → 0，180° → −1。对应调音台相关表 / 利萨图：+1 为 45° 直线，0 为圆，−1 为反相。分母为 0 返回 `NAN`。

**A4 过零测频** — 只记负向过零（`x[i-1] >= 0 && x[i] < 0`）。只测一个方向时，相邻间隔是**整周期**：`f = fs / avg_interval`（不要套「正负都算」时的 `/2`）。护栏：过零不足、频率越出 `[50, fs]`。

**A5 归一化** — 按通道对峰值缩放，映射到 GL 坐标 `[-1, 1]`，保留约 0.8 余量。

## 怎么练

验收测试和 Makefile 是脚手架；**核心循环自己写**（先测后实现，全绿再改参数做变体）。面试要能讲清：L24 为什么要符号扩展、为什么只测负向过零、为什么相关前要减均值、为什么归一化留 0.8。

## 环境

本机 Linux 或 WSL 即可。纯算法层不碰寄存器 / DMA / 中断；交叉编译与板端实测不在本仓库当前范围。
