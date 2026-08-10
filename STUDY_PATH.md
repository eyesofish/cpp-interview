# 2027 C++ 后端学习路径

## 目标

把仓库从“看过很多题”变成四种可验证能力：

1. 算法题能独立写对。
2. 项目能经受连续追问。
3. 系统设计能从约束推导，而不是堆名词。
4. C++、OS、网络和存储基础回答准确。

## 四条主线并行

### A. 算法与手写

每周至少 5 次限时训练：

- 先独立写，再看答案。
- 必须说清复杂度、边界和替代方案。
- 写完补最少 3 个测试：正常、边界、反例。
- 错题按“误解题意 / 模型错误 / 边界遗漏 / 实现 bug / 复杂度失控”归因。

入口：[`algorithms/README.md`](algorithms/README.md) 和 [`interview/shousi/README.md`](interview/shousi/README.md)。

### B. 项目深挖

每周只选一个真实项目，持续向下追：

- 为什么做，约束是什么。
- 请求和数据怎样流动。
- 最难的 bug、性能瓶颈和失败路径是什么。
- 指标如何采集，优化前后如何证明。
- 如果流量、数据量或团队规模扩大 10 倍，哪里先坏。

使用 [`interview/guides/project-deep-dive.md`](interview/guides/project-deep-dive.md) 生成项目卡。

### C. 系统设计

每周完成 1 个完整设计：

- 需求与容量估算。
- API、数据模型和核心组件。
- 一致性、可用性、扩展性和成本取舍。
- 超时、重试、幂等、限流、降级和恢复。
- 指标、日志、追踪、告警与安全。

模板见 [`interview/guides/system-design.md`](interview/guides/system-design.md)。

### D. 基础与工程

按以下顺序建立主干：

1. [`interview/notes/2027-core-topics.md`](interview/notes/2027-core-topics.md)
2. [`interview/notes/05_C++底层高频速补.md`](interview/notes/05_C++底层高频速补.md)
3. [`interview/notes/10_C++底层高频自测题.md`](interview/notes/10_C++底层高频自测题.md)
4. [`cpp-language/README.md`](cpp-language/README.md)
5. [`interview/notes/concurrency-memory-model.md`](interview/notes/concurrency-memory-model.md)
6. [`interview/notes/linux-network-rpc.md`](interview/notes/linux-network-rpc.md)
7. [`interview/notes/storage-cache-core.md`](interview/notes/storage-cache-core.md)

长笔记 `C++.md` 和 `cpp_8_parts.md` 只用于查漏，不用于从头背到尾。

## 八周执行版

| 周次 | 基础主线 | 算法 | 项目 / 设计 |
|---|---|---|---|
| 1 | 生命周期、RAII、智能指针、STL | 数组、哈希、链表 | 完成一个项目总览和架构图 |
| 2 | 值类别、移动、模板、异常安全 | 栈、队列、二分 | 深挖一次故障或 bug |
| 3 | 线程、锁、条件变量、线程池 | 树、堆 | 设计限流器或任务队列 |
| 4 | 原子、内存序、竞态、死锁 | 图、拓扑、并查集 | 设计缓存系统 |
| 5 | Linux 进程、内存、文件与 I/O | 滑窗、区间 | 设计短链或通知系统 |
| 6 | TCP、HTTP、TLS、RPC | 基础 DP | 项目性能与容量复盘 |
| 7 | MySQL、Redis、一致性 | 混合模拟 | AI/RAG 项目工程化复盘 |
| 8 | 全量查漏与口述 | 模拟面试 | 两轮完整项目 + 系统设计模拟 |

## 每天 90 分钟最小闭环

1. **35 分钟算法**：限时完成一题并测试。
2. **20 分钟基础**：只攻一个概念，写出 60 秒答案。
3. **25 分钟项目/系统设计**：回答一个连续追问。
4. **10 分钟复盘**：记录错误类型和下一次验证动作。

## 回答验收

一个知识点只有同时满足以下条件才算掌握：

- 能先给结论，不绕圈。
- 能区分标准保证和常见实现。
- 能画出关键对象、线程或数据的关系。
- 能给一个最小代码或真实项目例子。
- 能说出失败模式、取舍和验证方法。

统一格式见 [`interview/guides/answer-quality.md`](interview/guides/answer-quality.md)。

## 停止背诵的信号

遇到以下材料，先降级到 Reference：

- 用“永远、一定、所有编译器”描述实现细节。
- 把 UB 的一次输出当作语言规则。
- 只有标准答案，没有边界、反例和运行证据。
- 只写 API 名称，不讲生命周期、并发或错误路径。
- 项目只讲用了什么技术，不讲为什么、效果和代价。

## 最终通过标准

- 连续两周算法模拟中，核心题型能在时限内完成并自测。
- 每个主项目都有一份可核验项目卡，至少包含一个失败故事和一组指标。
- 至少完成 6 个系统设计题，并能覆盖异常路径。
- 核心 C++ / OS / 网络 / 数据库题不存在已知事实错误。
- `./scripts/verify.sh` 通过。
