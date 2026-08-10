# Concept Demos

Concept demo 的目标是用最小实验回答三个问题：

1. 正确规则是什么。
2. 错误写法为什么失败。
3. 在真实项目里怎样识别和验证。

## 目录

| 主题 | 入口 | 重点 |
|---|---|---|
| 条件变量 | [`concept-demo-cpp-condition-variable/README.md`](concept-demo-cpp-condition-variable/README.md) | 谓词、虚假唤醒、通知时机 |
| 整数溢出 | [`concept-demo-cpp-int-overflow-trap/README.md`](concept-demo-cpp-int-overflow-trap/README.md) | 有符号 UB、边界检查、UBSan |
| 成员函数指针 | [`concept-demo-cpp-member-func-ptr/README.md`](concept-demo-cpp-member-func-ptr/README.md) | 对象绑定、`std::invoke`、回调 |
| 环形缓冲区 | [`concept-demo-ring-buffer/README.md`](concept-demo-ring-buffer/README.md) | 索引不变量、满/空语义、并发边界 |
| 时间轮 | [`concept-demo-timing-wheel/README.md`](concept-demo-timing-wheel/README.md) | 定时任务分桶、轮次和精度取舍 |

## 规则

- 默认编译命令必须成功。
- 故意失败的代码通过显式宏触发，例如 `-DSHOW_DIRECT_CALL_ERROR`。
- 未定义行为只能用于 sanitizer 教学，不能把某次输出写成“预期结果”。
- 文档命令、源码状态和实际输出必须一致。
