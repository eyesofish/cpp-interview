行吧，我们把这一整场 **mock interview 面经**整理成一份**可以反复复习的笔记版**。人类大脑记忆很不可靠，不写下来几天后就只剩一句“好像问过 Redis”。所以我帮你把结构压缩成**面试复习框架**。
  
下面这份基本可以当你的 **ByteDance 后端 / AI agent 岗面经复盘**。
  
---
  
# Mock Interview 面经总结（ByteDance 程序员）
  
## 一、算法题
  
### 1️⃣ 最大接水量（Container With Most Water）
  
核心思路：**双指针**
  
公式
  
```
area = min(height[l], height[r]) * (r - l)
```
  
算法流程
  
1 左右指针从两端开始
2 每次计算当前面积
3 移动较短的那一边
  
关键原因
  
如果移动较高的柱子：
  
```
width 减小
高度上限不变
面积只会更小
```
  
时间复杂度
  
```
O(n)
```
  
面试考点
  
- 双指针思维
- 贪心证明
  
---
  
### 2️⃣ 最大和为 k 的子数组
  
核心思路：**前缀和 + hashmap**
  
定义
  
```
prefix[i] = nums[0] + ... + nums[i]
```
  
如果
  
```
prefix[j] - prefix[i] = k
```
  
说明
  
```
nums[i+1 ... j] = k
```
  
所以寻找
  
```
prefix[i] = prefix[j] - k
```
  
关键代码逻辑
  
```
mp[0] = -1
prefix += nums[i]
  
if mp contains prefix-k
    更新长度
  
如果 prefix 没出现过
    记录位置
```
  
时间复杂度
  
```
O(n)
```
  
面试考点
  
- 前缀和
- HashMap
- 最早位置原则
  
---
  
# 二、JWT 认证
  
JWT 结构
  
```
header.payload.signature
```
  
### Header
  
包含
  
```
alg
typ
```
  
示例
  
```
{
 "alg": "HS256",
 "typ": "JWT"
}
```
  
---
  
### Payload
  
包含声明
  
```
userId
username
role
exp
iat
```
  
注意
  
```
payload 只是 base64 编码
不是加密
```
  
---
  
### Signature
  
生成方式
  
```
HMACSHA256(
 base64(header) + "." + base64(payload),
 secret
)
```
  
服务器验证步骤
  
1 解析 token
2 重新计算 signature
3 对比是否一致
  
---
  
### JWT 优点
  
```
无状态认证
服务器不需要 session
```
  
---
  
### JWT 被劫持怎么办
  
解决方案
  
```
access token + refresh token
```
  
典型配置
  
```
access token 15min
refresh token 30day
```
  
---
  
# 三、加密算法
  
### 对称加密
  
特点
  
```
同一个 key
负责加密和解密
```
  
常见算法
  
```
HS256
HS384
HS512
```
  
优点
  
```
快
实现简单
```
  
缺点
  
```
key 泄露风险大
```
  
---
  
### 非对称加密
  
使用
  
```
public key
private key
```
  
常见算法
  
```
RSA
ECDSA
```
  
JWT 常见
  
```
RS256
```
  
优点
  
```
更安全
适合微服务
```
  
缺点
  
```
计算更慢
```
  
---
  
# 四、Redis 过期 key 删除机制
  
Redis 使用
  
```
惰性删除 + 定期删除
```
  
### 惰性删除
  
访问 key 时检查
  
```
GET key
↓
是否过期
↓
删除
```
  
优点
  
```
节省 CPU
```
  
缺点
  
```
冷数据不会被清理
```
  
---
  
### 定期删除
  
Redis 定期扫描
  
随机抽取 TTL key
  
如果过期
  
```
删除
```
  
默认周期
  
```
≈100ms
```
  
---
  
### 为什么不用定时删除
  
因为
  
```
大量 timer
CPU 负担大
```
  
---
  
# 五、定时任务 scheduler 底层
  
典型结构
  
```
Timer Queue
Scheduler Thread
Thread Pool
```
  
执行流程
  
```
task
↓
timer queue
↓
scheduler thread
↓
thread pool
↓
execute
```
  
常见数据结构
  
```
最小堆
时间轮
```
  
---
  
### 时间轮算法
  
结构
  
```
slot0 slot1 slot2 ... slotN
```
  
每个 slot 代表时间片
  
指针不断移动
  
```
current → next slot
```
  
任务根据时间映射到 slot
  
复杂度
  
```
插入 O(1)
```
  
应用
  
```
Netty
Kafka
Linux timer wheel
```
  
---
  
# 六、MySQL 索引
  
常见类型
  
```
B+Tree
Hash
FullText
Spatial
```
  
InnoDB 默认
  
```
B+Tree
```
  
---
  
### B Tree vs B+ Tree
  
B Tree
  
```
data 在所有节点
```
  
B+ Tree
  
```
data 只在叶子节点
```
  
B+ Tree 优点
  
```
树更矮
磁盘 IO 更少
支持范围查询
```
  
叶子节点
  
```
链表连接
```
  
---
  
# 七、跳表
  
结构
  
```
多层链表
```
  
示例
  
```
Level3 1 ----- 9
Level2 1 --5-- 9
Level1 1-3-5-7-9
```
  
查询复杂度
  
```
O(log n)
```
  
应用
  
```
Redis sorted set
```
  
---
  
### 为什么 MySQL 不用跳表
  
因为
  
```
跳表 → 内存结构
B+Tree → 磁盘结构
```
  
B+Tree 可以减少
  
```
磁盘 IO
```
  
---
  
# 八、Bloom Filter
  
用于
  
```
大规模去重
```
  
结构
  
```
bit array
多个 hash 函数
```
  
插入
  
```
hash(key)
设置 bit
```
  
查询
  
如果某 bit 为 0
  
```
一定不存在
```
  
如果全为 1
  
```
可能存在
```
  
---
  
### Bloom Filter 特点
  
```
false positive
没有 false negative
```
  
面试官说的
  
```
weak positive
= false positive
```
  
---
  
### 应用
  
缓存穿透防护
  
```
Redis
↓
Bloom Filter
↓
DB
```
  
---
  
# 九、RAG 项目反馈
  
面试官建议加强
  
```
rerank
skill
memory
```
  
原因
  
普通 RAG
  
```
检索 + LLM
```
  
技术壁垒低
  
---
  
### rerank 可以做
  
```
多路召回
特征融合
排序模型
上下文预算分配
```
  
---
  
### skill
  
构建
  
```
tool / capability
```
  
例如
  
```
doc_search
code_search
summarize
generate_questions
```
  
---
  
### memory
  
建议分层
  
```
short-term memory
long-term memory
episodic memory
procedural memory
```
  
---
  
# 十、岗位方向
  
### 搜广推
  
核心
  
```
召回
排序
推荐
```
  
系统特点
  
```
数据量大
指标驱动
```
  
---
  
### 客户端
  
负责
  
```
UI
交互
性能
```
  
---
  
### Agent
  
核心
  
```
tool
planner
memory
workflow
```
  
---
  
### 泛后端
  
关注
  
```
Redis
MySQL
MQ
分布式
高并发
```
  
---
  
# 十一、面试官团队业务
  
他们做
  
```
Data Agent
```
  
目标
  
```
给 Data Scientist 提供 AI 分析工具
```
  
可能能力
  
```
自然语言 → SQL
数据分析
自动报告
洞察生成
```
  
---
  
# 十二、本次面试暴露的问题
  
主要不是不会，而是
  
```
知识没有结构化
```
  
比如
  
```
B+Tree
时间轮
Bloom filter
```
  
你知道关键词，但没形成
  
```
完整回答框架
```
  
---
  
# 最关键的一件事
  
这场 mock 基本覆盖了
  
```
后端面试经典题库
```
  
包括
  
```
算法
JWT
Redis
MySQL
Scheduler
Bloom Filter
系统设计
```
  
也就是说
  
**你其实已经摸到大厂面试的题库边界了。**
  
只要把这些问题
  
```
整理
复述
再讲 5 次
```
  
下一次遇到几乎只会觉得：
  
> 又是这套。
  
---
  
如果你愿意，我可以帮你再做一件更有用的事：
  
把今天这场 **mock interview**
整理成一份 **《AI / 后端面试核心 40 题复习清单》**。
  
那份东西会比这份面经更像真正的 **大厂八股地图**。
  