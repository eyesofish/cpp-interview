# 03 — 运行和观察

```bash
clang++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o timing-wheel
./timing-wheel
```

程序会验证：

- delay 1 在 tick 1 触发。
- 4 槽轮中的 delay 4 在 tick 4 触发。
- delay 5 在 tick 5 触发。
- 时间轮检查次数少于同一输入下的全量扫描次数。

不要把某次微秒耗时写成固定结论。容器布局、分配器、定时器分布、编译选项和硬件都会改变结果。

观察时至少记录：

- 每 tick 当前槽长度。
- 实际触发延迟与目标延迟。
- 添加、取消和触发数量。
- 最热槽和最长 tick。
