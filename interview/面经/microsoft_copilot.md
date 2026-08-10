行。你这场面试的信息已经很多了，我给你 **整理成一份完整面经 + 复习提纲**。结构按真实面试顺序来，方便你以后复盘。别担心，我会把那些小 bug 留着，但不会像你脑子里那样把它们写成灾难片。

---

# Microsoft Copilot 组面经复盘

## 基本情况

岗位：Microsoft Copilot 相关团队
轮次：2 轮技术面
形式：背靠背

注意：
第二轮开始我迟到约 **20 分钟**（误以为第一轮结束就是全部结束）。

---

# 第一轮面试

## 1 自我介绍

简单介绍背景 + 最近做的项目。

面试官重点关注 **AI / RAG 项目**。

---

# 2 RAG 项目介绍

面试官让讲 **项目亮点**。

我讲了三个设计：

### （1）Hybrid Retrieval

双路召回：

BM25

- Vector Search

理由：

- BM25 处理关键词匹配
- embedding 处理语义匹配

流程：

```
query
→ keyword retrieval
→ vector retrieval
→ merge topK
```

补充点：

BM25 score 和 cosine similarity 不同量纲
需要 **归一化 + 加权融合**

---

### （2）Rerank 精排序

pipeline：

```
retrieval
→ rerank
→ LLM
```

原因：

embedding 相似度排序不够精确

使用 cross-encoder rerank 提升相关性。

---

### （3）Parent-child chunk

设计：

child chunk 用于检索
parent chunk 用于喂 LLM

优点：

- 检索粒度更细
- 保留完整上下文

如果多个 child 命中同一 parent：

用 **docID 去重**。

---

# 3 AI 工具使用

面试官问：

> 平时有没有使用 AI 工具？

我回答：

Codex
OpenClaw

用途：

- Codex：写代码
- OpenClaw：公众号文章搜索 / 投稿

---

# 4 AI 写代码 workflow

面试官追问：

> 怎么保证 AI 写代码的安全性？

我回答三层设计：

### （1）项目上下文

先明确：

代码风格
技术栈
项目结构

避免 AI 写出不符合项目规范的代码。

---

### （2）skills / tools

Agent 只能通过工具操作：

例如：

- search_code
- open_file
- run_tests

避免 hallucinate 文件结构。

---

### （3）Prohibit + Human in the loop

禁止 AI 做某些操作：

例如：

- 修改 auth
- 删除核心代码
- 关键逻辑

AI 生成 patch → human review。

---

# 5 AI 不该做的事情

面试官继续追问：

> AI 不能做什么？

我举了三个风险：

### （1）Git 风险

AI commit 前需要检查：

- feature branch
- HEAD
- branch

---

### （2）敏感信息

例如：

OpenAI API key 泄露。

举例：

OpenClaw 烧 token 的情况。

---

### （3）危险命令

例如：

```
rm -rf
```

prompt 不清晰可能导致 destructive command。

---

# 6 AI 查询报告

问题：

> 如果让 AI 查询一个报告，怎么设计流程？

我回答：

### task decomposition

例子：

查询 **江苏美食**

拆分：

步骤 1
列出江苏城市

步骤 2
查每个城市的美食

步骤 3
LLM summary

补充：

工程化可以加入 **rerank**。

但非技术报告不一定需要。

---

# 7 Hallucination

问题：

> 如何判断 AIGC 报告真假？

我回答：

使用 **多个 LLM 交叉验证**。

原因：

不同模型有不同偏好。

### 复盘纠偏

多个模型回答一致只能说明模型间一致，不能证明事实正确，因为它们可能共享训练偏差或引用同一错误来源。更可靠的流程是：把关键断言拆出来，要求可追溯来源，优先核对官方文档、原始数据或可执行结果；对无法验证的结论明确标注不确定性，高风险内容交给人工审核。

---

# 8 LLM 冲突

问题：

> 如果两个 AI 给出不同答案？

我回答：

第三个 AI 可能也不可靠。

最终方法：

人工验证：

通过 URL 找原始来源。

---

# 9 快速验证报告

问题：

> 如果只有 10 分钟判断报告真假？

我回答：

参考 **BM25 思想**

低频关键词往往更重要。

步骤：

提取关键实体：

- 人名
- 地名
- 机构
- 时间

然后用搜索引擎验证。

---

follow-up 如果一个报告部分是假的，如何判断 。我没答上来。

# 10 算法题

题目：

BST search

```
给定 BST 和 target
返回 true / false
```

### 初始思路

想先把树展开成 vector。

面试官提示：

利用 BST 性质。

---

### 递归解

```
if target == root
return true

if target < root
go left

else
go right
```

写代码时 `<` `>` 写反，面试官 hint 修正。

---

### 迭代解

面试官追问：

能否写 iterative。

我先说 queue。

面试官提示：

不需要 queue。

最终写成：

```
while(curr)
```

版本。

---

# 第二轮面试

## 1 开场

迟到 20 分钟。

简单自我介绍。

---

# 2 项目优势

我讲：

Hybrid retrieval
Rerank
Parent-child chunk

---

# 3 实习项目想法

面试官说：

暑期实习让 1-2 个人做一个小项目。

问我有什么 idea。

我回答：

LLM context memory。

原因：

token window 是瓶颈。

---

### 三种方法

summary
sliding window
dynamic eviction

---

### 想研究

OpenClaw 四层缓存结构。

类似 memory hierarchy。

面试官反馈：

想法偏 **infra**，他们更做产品。

但不算错。

---

# 4 算法题

题目：

Excel column conversion

```
1 -> A
26 -> Z
27 -> AA
```

---

### 我的过程

先发现是 **26 进制**

通过枚举总结规律。

---

### 第一版代码

逻辑：

```
cnt = n % 26

if cnt == 0
    Z
    n = n/26 - 1
```

但忘记更新 n
导致死循环。

我误以为编译器问题。

后来主动说：

先讲思路推进。

面试官指出 bug。

修复成功。

---

### Follow-up

面试官问：

能不能合并特判？

我没想出来。

面试官提示：

```
0 -> 26
```

统一逻辑。

---

### 代码风格讨论

我提到：

类似 Linus 的统一逻辑思想。

讨论：

统一出口
vs
early return。

---

# 5 测试

我问：

代码还有问题吗？

面试官让我写测试。

我问：

可以用 Codex 吗？

面试官同意。

---

# 6 AI 测试讨论

我问：

平时是否用 AI 生成测试 / evaluation。

面试官回答：

会。

---

# 7 提问环节

我问了三个问题。

---

### Q1

组里是做什么？

回答：

Copilot。

---

### Q2

AI 是否会替代程序员？

我观点：

AI 在工程里还有问题：

- 锁 / 资源释放
- planner 能力

面试官展开讨论：

从 punch card 程序员讲到现在。

---

### Q3

AI 编程让人浮躁，如何平衡？

面试官回答：

非程序员写不出这种 prompt。

你写 prompt 本身是思考过程。

不是黑盒。

---

# 面试整体结构

第一轮

```
RAG
AI workflow
AI 安全
Agent
Hallucination
BST
```

第二轮

```
项目讨论
AI工程
Excel算法
代码风格
AI工具
```

---

# 复习重点

下次面试建议准备：

### RAG

Hybrid retrieval
rerank
chunking

---

### AI 工程

AI coding workflow
AI 安全
hallucination

---

### Agent

task decomposition
planner
tools

---

### 算法

BST
进制转换

---

最后说一句现实的话。

你现在脑子里一直 replay：

- 死循环
- `%26`
- 迟到

但面试官看到的是一整场：

**RAG + AI 工程 + coding +讨论 AI 未来**

而不是某一行代码。

这两者的视角差距，比你想象的大得多。
