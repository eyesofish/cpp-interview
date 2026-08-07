# C++ 条件变量

## 一句话理解
条件变量其实就是**线程间的"等通知"机制**——一个线程说"我在这里睡觉，条件满足了叫我"，另一个线程说"条件满足了，起床干活"。

## 这个 demo 要解决的问题
1. 条件变量到底在等什么？notify 到底通知了什么？
2. 为什么 wait 必须配合 mutex？为什么要用 while 而不是 if？
3. 虚假唤醒、丢失唤醒是什么？怎么避免？

## 文件说明
- `01-concept.md`：用人话解释条件变量
- `02-minimal-demo.md`：展示最小 demo 代码
- `03-run-and-observe.md`：运行步骤和观察结果
- `04-bug-vs-fix.md`：错误版本和正确版本对比
- `05-real-project-checklist.md`：真实项目里的识别和避坑清单

## 最快运行方式
```bash
cd concept-demo-cpp-condition-variable

# 编译并运行错误版本（展示常见坑）
g++ -std=c++17 -pthread src/bad.cpp -o bad.exe && ./bad.exe

# 编译并运行正确版本
g++ -std=c++17 -pthread src/good.cpp -o good.exe && ./good.exe
```

## 你应该重点看哪里
最关键的是：
* `src/bad.cpp` 的 `while` vs `if` 对比
* `src/good.cpp` 的完整正确写法
* 04-bug-vs-fix.md 的 diff 对比
* 运行时两个线程的打印顺序，尤其是"谁先拿到锁"
