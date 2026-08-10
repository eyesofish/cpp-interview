# 时间轮

## 一句话理解

时间轮把定时器按到期槽位分桶，使每次 tick 只检查当前桶，而不是扫描全部定时器。

## 重要边界

- tick 不是最坏 O(1)，而是 O(当前槽中的定时器数量)。
- 同一槽可能很热，分布与精度会影响性能。
- 本 demo 是“单层轮 + 圈数”，不伪装成已实现层级级联。
- 实际性能必须用真实定时器分布和取消负载测量。

## 运行

```bash
cd concept-demos/concept-demo-timing-wheel
clang++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o timing-wheel
./timing-wheel
```

程序包含 `delay == slots` 和 `delay == slots + 1` 的边界断言，用于防止 off-by-one。
