# Design Patterns

设计模式不是背“定义、优点、缺点”，而是解释对象关系和变化方向。

## 当前示例

- [`adapter/adapter.cc`](adapter/adapter.cc)
- [`builder/builder.cc`](builder/builder.cc)
- [`factory/factory_model.cc`](factory/factory_model.cc)

## 回答模板

1. 当前变化点是什么。
2. 不使用模式会出现什么耦合。
3. 模式引入了哪些对象和生命周期。
4. 所有权由谁负责，是否需要多态析构。
5. 并发访问是否安全。
6. 模式带来的间接层、分配和测试成本是什么。
7. 什么时候简单函数、组合或模板更合适。

能把模式放回真实代码和取舍里，比背 UML 更重要。
