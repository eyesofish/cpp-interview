# 材料地图与可信度

## 等级定义

| 标记 | 等级 | 使用方式 |
|---|---|---|
| C | Canonical | 主线学习；修改后必须验证 |
| R | Reference | 查漏和扩展；内容可能包含历史表述或实现细节 |
| A | Archive / Private | 保存原始经历；不等于正确答案 |
| S | Scratch | 临时实验；不承诺完整、可移植或可编译 |
| V | Vendored | 第三方快照；只读，不纳入一方代码质量结论 |

## 根入口

| 等级 | 材料 | 说明 |
|---|---|---|
| C | [`README.md`](README.md) | 仓库定位与入口 |
| C | [`STUDY_PATH.md`](STUDY_PATH.md) | 训练顺序和验收标准 |
| C | [`interview/guides/`](interview/guides/) | 回答、项目、系统设计、AI 工程模板 |
| C | [`interview/notes/2027-core-topics.md`](interview/notes/2027-core-topics.md) | 必会与降级清单 |
| C | [`interview/notes/concurrency-memory-model.md`](interview/notes/concurrency-memory-model.md) | 并发与内存模型主干 |
| C | [`interview/notes/linux-network-rpc.md`](interview/notes/linux-network-rpc.md) | Linux、网络与 RPC 主干 |
| C | [`interview/notes/storage-cache-core.md`](interview/notes/storage-cache-core.md) | MySQL、Redis 与缓存主干 |

## 分区

| 等级 | 路径 | 备注 |
|---|---|---|
| C/R | [`algorithms/`](algorithms/) | 教程为主线；ACM 快照为参考 |
| C | [`concept-demos/`](concept-demos/) | 通过最小实验理解概念 |
| C/R/V | [`concurrency/`](concurrency/) | 一方教程优先，第三方快照只读 |
| C/R | [`cpp-language/`](cpp-language/) | 深度教程优先，单文件实验次之 |
| R | [`design-patterns/`](design-patterns/) | 用于讨论取舍，不背定义 |
| C/R/A | [`interview/`](interview/) | 指南、笔记、手写与私有复盘 |
| S | [`scratch/`](scratch/) | 不作为结论来源 |

## 重点文件

| 等级 | 文件 | 当前定位 |
|---|---|---|
| C | `interview/notes/05_C++底层高频速补.md` | 快速复习；仍应结合勘误和实验 |
| C | `interview/notes/10_C++底层高频自测题.md` | 自测题，不先看答案 |
| R | `interview/notes/C++.md` | 大型历史汇编，已加可信度警告 |
| R | `interview/notes/cpp_8_parts.md` | 压缩问答，适合查漏而非背诵 |
| R | `interview/notes/database_8_parts.md` | MySQL 基础参考 |
| R | `interview/notes/filesystem_analysis.md` | 文件系统学习检查点，仍在扩展 |
| A | `interview/面经/` | 私有原始复盘 |

## 冲突处理顺序

1. 语言标准或产品官方文档。
2. 可复现的最小实验、编译器诊断、sanitizer 或测试。
3. Canonical 材料。
4. Reference 笔记。
5. 原始面经和 scratch。

不要用更低等级材料覆盖更高等级证据。
