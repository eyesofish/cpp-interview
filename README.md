# C++ Interview Prep / 2027 C++ 后端面试训练库

> 这不是一份可以原样背诵的“答案大全”，而是一套面向 2027 秋招的训练仓库。
> 八股负责过筛，真正拉开差距的是算法稳定性、项目深挖、系统设计和工程判断。

## 从这里开始

1. 按 [`STUDY_PATH.md`](STUDY_PATH.md) 建立并行训练节奏。
2. 用 [`MATERIALS_MAP.md`](MATERIALS_MAP.md) 判断材料是主线、参考、私有归档还是实验草稿。
3. 先读 [`interview/notes/2027-core-topics.md`](interview/notes/2027-core-topics.md)，明确必会项与降级项。
4. 回答任何题目前，按 [`interview/guides/answer-quality.md`](interview/guides/answer-quality.md) 区分标准事实、常见实现和平台细节。

## 训练时间建议

这是仓库的训练资源分配，不是对所有公司面试权重的客观统计。

| 主线 | 建议占比 | 通过标准 |
|---|---:|---|
| 算法与手写 | 30% | 能独立写对、解释复杂度、补边界测试 |
| 项目深挖 | 30% | 能讲设计动机、数据流、瓶颈、故障、指标和取舍 |
| 系统设计 | 25% | 能从约束和容量推导架构，并覆盖失败处理与可观测性 |
| C++ / OS / 网络 / 存储基础 | 15% | 核心问题准确，知道标准边界，不背 ABI 传说 |

四条线必须并行。不要等“八股背完”才开始算法、项目和系统设计。

## 2027 必须掌握

- **Modern C++**：对象生命周期、RAII、值类别与移动语义、智能指针、STL、模板基础、异常安全。
- **并发与内存模型**：线程生命周期、互斥量、条件变量、原子操作、happens-before、线程池、死锁与竞态排查。
- **Linux 与系统**：进程/线程、虚拟内存、文件系统、I/O 多路复用、性能分析、sanitizer。
- **网络与服务端**：TCP、HTTP、TLS、长连接、超时、重试、幂等、背压、RPC 与序列化。
- **存储**：MySQL 索引/事务/锁/执行计划，Redis 数据结构、缓存一致性与热点治理。
- **算法**：数组、哈希、链表、树、图、堆、二分、滑窗、区间、基础动态规划。
- **项目与设计**：容量、延迟、吞吐、一致性、可用性、观测、降级、故障恢复和成本。

## 降低优先级

以下内容可以识别，但不应挤占主线训练：

- `register`、`auto_ptr`、`delete this`、main 前执行技巧等历史或危险写法。
- 精确背诵某个编译器的 vtable 布局、寄存器传参顺序、`vector` 扩容倍数。
- 孤立的 `sizeof`、宏替换、冷门语法谜题。
- 只会说模式定义，却讲不出生命周期、所有权、并发和错误处理的设计模式题。

## AI / Agent 方向

只背 RAG、Memory、Function Calling、MCP 等名词不算项目能力。至少要能说明：

- 数据怎样进入检索链路，如何切分、召回、融合、重排和引用来源。
- 如何做离线评测、线上指标、回归集和失败案例分析。
- token、模型调用、重排和外部工具分别带来多少成本与延迟。
- 超时、限流、重试、幂等、循环终止、工具失败和降级怎样处理。
- prompt injection、越权工具调用、敏感数据和审计日志怎样防护。

完整检查表见 [`interview/guides/ai-agent-engineering.md`](interview/guides/ai-agent-engineering.md)。

## 材料分区

| 等级 | 含义 | 典型路径 |
|---|---|---|
| **Canonical** | 推荐主线，要求答案与示例可验证 | `STUDY_PATH.md`、`interview/guides/`、部分 concept demo |
| **Reference** | 可查阅，但不保证每段都已完成事实审计 | `interview/notes/C++.md`、`cpp_8_parts.md`、ACM 旧题 |
| **Archive / Private** | 原始面经，只记录当时问答，不等于标准答案 | `interview/面经/` |
| **Scratch** | 临时实验，不作为面试结论来源 | `scratch/`、本地 `inbox/` |

看到冲突时，以 C++ 标准、权威文档、可复现实验和 Canonical 材料为准，不以“某篇笔记写过”为准。

## 目录

```text
cpp-interview/
├── algorithms/          # 算法教程、LeetCode 与竞赛快照
├── concept-demos/       # 可运行的概念实验，含正确/错误对照
├── concurrency/         # 线程、线程池、环形队列和并发设计
├── cpp-language/        # C++ 语言特性与生命周期实验
├── design-patterns/     # 设计模式最小示例
├── interview/
│   ├── guides/          # 回答标准、项目深挖、系统设计、AI 工程
│   ├── notes/           # 主题笔记；包含主线与历史参考
│   ├── shousi/          # 手写代码练习
│   └── 面经/             # 私有复盘归档，不作为标准答案
└── scratch/             # 临时实验
```

`inbox/` 是 gitignored 的本地草稿区，不属于仓库材料。

## 核心入口

| 目标 | 入口 |
|---|---|
| 2027 总路线 | [`STUDY_PATH.md`](STUDY_PATH.md) |
| 资料可信度地图 | [`MATERIALS_MAP.md`](MATERIALS_MAP.md) |
| C++ 必会/降级清单 | [`interview/notes/2027-core-topics.md`](interview/notes/2027-core-topics.md) |
| 并发与内存模型 | [`interview/notes/concurrency-memory-model.md`](interview/notes/concurrency-memory-model.md) |
| Linux / 网络 / RPC | [`interview/notes/linux-network-rpc.md`](interview/notes/linux-network-rpc.md) |
| MySQL / Redis | [`interview/notes/storage-cache-core.md`](interview/notes/storage-cache-core.md) |
| 项目深挖 | [`interview/guides/project-deep-dive.md`](interview/guides/project-deep-dive.md) |
| 系统设计 | [`interview/guides/system-design.md`](interview/guides/system-design.md) |
| AI / Agent 工程 | [`interview/guides/ai-agent-engineering.md`](interview/guides/ai-agent-engineering.md) |
| C++ 快速复习 | [`interview/notes/05_C++底层高频速补.md`](interview/notes/05_C++底层高频速补.md) |
| C++ 自测 | [`interview/notes/10_C++底层高频自测题.md`](interview/notes/10_C++底层高频自测题.md) |
| 并发进阶 | [`concurrency/README.md`](concurrency/README.md) |
| 算法训练 | [`algorithms/README.md`](algorithms/README.md) |

## 验证

```bash
./scripts/verify.sh
```

校验脚本只覆盖列入可信清单的一方示例。第三方快照、故意失败的示例、历史竞赛代码和 scratch 不会伪装成“全仓可编译”。

## 隐私

本仓库为私有仓库。`interview/面经/` 可能包含个人面试信息，不应复制到公开仓库、外部服务或公开回答中。
