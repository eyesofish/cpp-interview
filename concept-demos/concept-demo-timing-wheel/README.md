# 时间轮算法

## 一句话理解

时间轮其实就是**用数组的下标代替遍历**——把"未来某个时刻要做的事"哈希到一个环形数组的槽位里，指针每走一步，直接取当前槽位里的任务执行，不用扫描所有任务。

## 这个 demo 要解决的问题

1. 为什么定时器多了以后，遍历所有定时器会卡？
2. 时间轮怎么做到 O(1) 的滴答操作？
3. 时间轮最怕什么？怎么用层级时间轮解决？

## 文件说明

- `01-concept.md`：人话版解释
- `02-minimal-demo.md`：最小 demo 设计思路
- `03-run-and-observe.md`：一步步跑，一步步看
- `04-bug-vs-fix.md`：朴素扫描（Bug）vs 时间轮（Fix）对比
- `05-real-project-checklist.md`：真实项目里怎么识别和用

## 最快运行方式

```bash
cd concept-demo-timing-wheel
g++ -std=c++17 -O2 main.cpp -o main.exe
./main.exe
```

## 你应该重点看哪里

最关键的是：
- `main.cpp` 里 NaiveScheduler::tick()（第 30 行附近）— 每 tick 扫全部定时器
- `main.cpp` 里 TimingWheel::tick()（第 90 行附近）— 每 tick 只处理当前槽
- 运行输出里朴素版 vs 时间轮版的扫描次数差异
- 10000 个定时器场景下的耗时对比
