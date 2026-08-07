# HPE Software Engineering 面经复盘（系统/底层方向）

## 1. 基本信息
- 公司：HPE
- 岗位：Software Engineering（你描述为非 IT 岗，但问题明显偏系统/底层）
- 面试特点：强烈基于简历深挖 + C/C++ 基础 + OS/并发基础
- 你的关键背景：简历里包含 TPM、secure boot、FreeBSD kernel、Post-Quantum 等关键词，触发高强度技术追问

## 2. 面试流程还原（按实际对话）
1. 先围绕简历实习经历深挖（真实性 + 细节）
2. 追问安全方向概念（TPM、Post-Quantum）
3. 考 C/C++ 基础机制（宏 vs inline）
4. 给 C 代码找错（scanf/malloc/free，溢出与内存安全）
5. 追问 OS 基础（polling、scheduler）
6. 追问并发基础（mutex vs semaphore）

## 3. 逐题复盘（问题 / 你的回答 / 正确答案）

### Q1: "What is TPM?"
- 你的回答：答不上来，后面临时编了一段 TPM 实习经历
- 问题点：技术细节不一致风险很高，后续轮次容易被交叉验证
- 正确答案（面试可用）：
  - TPM（Trusted Platform Module）是硬件安全芯片，用于安全生成/存储密钥，并支持平台完整性度量
  - 常见能力：密钥保护、PCR 度量、远程证明（attestation）、配合 secure boot 建立信任链
  - 不夸大经历，明确自己真实参与边界
- 英文模板：
  - "TPM is a hardware root-of-trust module. It securely stores keys and supports measured boot and attestation. In practice, it helps verify platform integrity before sensitive operations." 

### Q2: "Post-Quantum Computing"
- 你的回答：被问到了
- 正确答案（面试可用）：
  - 背景：量子算法（如 Shor）会威胁 RSA/ECC
  - PQC：使用抗量子算法（如格基方案）替代或混合现有公钥体系
  - 工程重点：迁移成本、性能、密钥/签名长度、兼容性
- 英文模板：
  - "Post-quantum cryptography aims to resist quantum attacks on RSA/ECC. The core challenge is migrating systems while balancing security, performance, and compatibility." 

### Q3: `return a > b ? 1 : 0;` 用宏和 inline 分别写，为什么问这个？
- 你的回答：被问到了这题
- 参考写法：
```c
#define GT_MACRO(a, b) ((a) > (b) ? 1 : 0)

static inline int gt_inline(int a, int b) {
    return a > b ? 1 : 0;
}
```
- 正确理解：
  - 宏是预处理替换：无类型检查，可能重复求值（如 `GT_MACRO(i++, j++)`）
  - inline 是函数语义：有类型检查，参数只求值一次，更安全可调试
  - 面试官在考：你是否理解“预处理器 vs 编译器语义”而不是只背语法

### Q4: scanf + malloc + 赋值 + free 的找错题
- 你的描述：读入一个数，分配 `x` 个 int，写入后 free
- 常见错误点（你这场被命中的方向）：
  - `scanf` 返回值未检查
  - `x * sizeof(int)` 可能溢出
  - `malloc` 未判空
  - 循环索引类型不一致（`size_t` vs `int`）
  - 输入上限未限制，可能导致极大分配
- 安全写法示例：
```c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(void) {
    size_t x;

    if (scanf("%zu", &x) != 1) {
        return 1;
    }

    if (x == 0 || x > SIZE_MAX / sizeof(int)) {
        return 1;
    }

    int *buffer = (int *)malloc(x * sizeof(*buffer));
    if (!buffer) {
        return 1;
    }

    for (size_t i = 0; i < x; ++i) {
        buffer[i] = (int)i;
    }

    free(buffer);
    return 0;
}
```

### Q5: 为什么会有 overflow 风险？
- 你的描述：提到了 `size_t` / overflow
- 正确点：
  - 关键风险在 `x * sizeof(int)` 的乘法溢出（即使 `x` 是 `size_t` 也可能 wrap-around）
  - 若 `x` 来自有符号整型并被转换成 `size_t`，也可能出现巨大值问题

### Q6: malloc 判空
- 你的回答：你意识到“可能分配失败”
- 这是加分点：系统面很看重
- 标准表述：
  - `malloc` 失败返回 `NULL`，不检查会导致空指针解引用
  - 必须在使用前判空并做错误处理

### Q7: CPU 轮询英文、目的、scheduler 如何选下一个任务
- 你的描述：被问了 polling、目的、调度器
- 正确答案（面试可用）：
  - CPU 轮询英文：Polling / Busy polling / Busy waiting（语境不同）
  - 目的：主动反复检查状态，换低延迟；代价是占 CPU
  - Scheduler 选任务：从 runnable 队列按策略选（如优先级、时间片、公平性）；RT 任务通常优先于普通任务
- 英文模板：
  - "Polling actively checks device or state changes, which can reduce latency but increases CPU usage. Schedulers pick the next runnable task based on policy such as priority, fairness, and time slice." 

### Q8: Mutex 和 Semaphore 区别与使用
- 你的回答："都是锁，信号量是 0/1 标识是否被锁"
- 问题点：属于“半对”，缺 ownership 和 counting 关键概念
- 正确答案（面试可用）：
  - Mutex：互斥锁，有所有权，谁加锁谁解锁，用于保护临界区
  - Semaphore：计数信号量，无所有权，表示可用资源数量（可为 0/1/N）
  - Binary semaphore 可以像锁，但语义不等于 mutex
  - 典型场景：
    - Mutex：共享数据结构保护
    - Semaphore：连接池、生产者消费者、限流/并发控制
- 英文模板：
  - "A mutex enforces mutual exclusion with ownership. A semaphore is a counting synchronization primitive without ownership, often used for resource limits or signaling." 

## 4. 这场面试的核心考察点（总结）
1. 简历真实性和可追问深度
2. C/C++ 基础是否扎实（不是会写语法，而是懂机制）
3. 内存与整数安全意识
4. OS/并发概念是否清晰、能落到工程语境

## 5. 你这次的主要失分点与修复策略
1. 失分点：TPM 相关“不会但硬答”
   - 修复：后续统一口径，明确“我做过相关场景，但 TPM 深度实现不是我主导”
2. 失分点：并发概念表述过粗
   - 修复：把 mutex/semaphore 的定义和场景背成 20 秒版本
3. 失分点：C 安全题缺系统化检查清单
   - 修复：固定按 `输入校验 -> 溢出检查 -> 分配判空 -> 边界访问 -> 释放` 顺序回答

## 6. 下次面试可直接复用的回答策略
1. 不会就先给边界："I haven't implemented X deeply, but my understanding is ..."
2. 对代码题按固定框架答，不乱跳点
3. 对系统概念必须给 trade-off（低延迟 vs 高 CPU、简单性 vs 公平性）
4. 简历每个关键词都准备 `定义 + 你做了什么 + 一个具体例子`

## 7. 临考前 30 分钟复习清单
1. TPM / secure boot / attestation 的 1 分钟口述
2. 宏 vs inline 的一个反例（`i++` 重复求值）
3. `scanf + malloc` 五步安全检查
4. Polling 与 interrupt 的对比
5. Mutex vs semaphore 的一句话定义 + 一个场景

---

如果你愿意，我下一步可以把这份面经再压缩成“英文口语速答版（每题 15~25 秒）”，专门用于下一轮面试前速背。
