# 运行和观察

## Step 1：进入目录
```bash
cd concept-demo-cpp-member-func-ptr/src
```

## Step 2：编译 bad.cpp — 看编译错误

```bash
g++ -std=c++17 -pthread bad.cpp -o bad 2>&1
```

### 预期输出（关键行已标注）
```
bad.cpp: In member function 'void RaftNode::demo()':
bad.cpp:10:9: error: must use '.*' or '->*' to call pointer-to-member function in 'ptr (...)', e.g. '(this->*ptr) (...)'
   10 |         ptr();
      |         ^~~
      → 现象 1：成员函数指针不能单独 () 调用

bad.cpp:13:37: error: no matching function for call to 'std::function<void()>::function(void (RaftNode::*)())'
   13 |         std::function<void()> f = &RaftNode::RunElectionLoop;
      |                                     ^~~~~~~~~~~~~~~~~~~~~~~~~~
      → 现象 2：成员函数指针不能隐式转成 std::function
```

## Step 3：运行 good.cpp — 看三种正确方式

```bash
g++ -std=c++17 -pthread good.cpp -o good && ./good
```

### 预期输出
```
[id=42] RunElectionLoop called        ← 方式 1: .* 直接调
[id=42] RunElectionLoop called        ← 方式 2: lambda 绑定
[id=42] RunElectionLoop called        ← 方式 3: std::bind 绑定
```

## Step 4：运行 invoke_demo.cpp — 看 INVOKE 差异

```bash
g++ -std=c++17 -pthread invoke_demo.cpp -o invoke_demo && ./invoke_demo
```

### 预期输出
```
[id=99] RunElectionLoop in thread     ← std::thread 自动绑定 this
[id=99] RunElectionLoop in thread     ← std::function 手动绑定后调用
```

## 观察重点

1. **bad.cpp 的两处编译错误**不是运行时错误，是类型系统不兼容——这告诉你成员函数指针和 `std::function` 是两个层面的东西
2. **good.cpp 三种方式输出完全一样**——说明三种方式效果等价，只是使用场景不同
3. **invoke_demo.cpp** `std::thread` 那行能编译——说明它内部走了 INVOKE 协议

## 现象解释

| 你看到了什么 | 这说明什么 |
|---|---|
| `ptr();` 编译错误："must use .* or ->*" | 成员函数指针不是普通函数指针，缺对象不能调 |
| `std::function<void()> f = &RaftNode::RunElectionLoop;` 编译错误 | `std::function` 不识别成员函数指针，不遵循 INVOKE 协议 |
| `std::thread(&RaftNode::RunElectionLoop, &node)` 能编译 | `std::thread` 遵循 INVOKE 协议，自动把 `&node` 当 `this` 用 |
| 三种绑定方式输出相同 | lambda / bind / .* 只是语法不同，本质都是"对象+方法"一起调 |
