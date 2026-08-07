# 05 手搓 Demo 步骤

## 步骤 1：写返回字符串的函数

```cpp
std::string makeString() {
    return "hello from temporary string";
}
```

作用：提供一个非常典型的“函数返回临时字符串”的来源。

## 步骤 2：写内存扰动函数

```cpp
void disturbMemory() {
    std::vector<std::string> junk;
    ...
}
```

作用：尽量覆盖或复用之前临时字符串所在的内存，让 UB 更容易显形。

## 步骤 3：写坏例子

```cpp
const char* p = makeString().c_str();
std::string_view sv = makeString();
```

作用：展示“借用临时对象内部数据”的风险。

## 步骤 4：写好例子

```cpp
std::string owner = makeString();
```

作用：让对象有明确的拥有者，生命周期覆盖使用区间。

## 步骤 5：加清晰输出

```cpp
std::cout << "[BAD const char*]\n";
std::cout << "[BAD string_view]\n";
std::cout << "[GOOD owner]\n";
```

作用：运行时一眼能看出每个 case 的结果。

## 步骤 6：用 ASan 跑

```bash
g++ -std=c++20 -O0 -g -fsanitize=address,undefined demo.cpp -o demo
./demo
```

可能报错类型：
- `stack-use-after-scope`
- `heap-use-after-free`

## 自检问题
为什么调成 `-O0` 反而更适合演示这类生命周期问题？

