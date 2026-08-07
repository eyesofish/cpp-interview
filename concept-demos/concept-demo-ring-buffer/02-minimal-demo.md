# 02｜最小 Demo 设计

## 这个 Demo 要证明什么

1. 写入顺序和读出顺序一致，即 FIFO。
2. 写满时不会覆盖未读数据，读空时不会读出垃圾。
3. 读出一个元素后，尾指针能够回绕并复用空槽。

## 文件结构

```text
cpp/
  BadRingBufferDemo.cpp
  RingBufferDemo.cpp
java/
  BadRingBufferDemo.java
  RingBufferDemo.java
```

## C++ 关键代码

```cpp
bool offer(T value) {
    if (full()) {
        return false;
    }
    slots_[tail_] = std::move(value);
    tail_ = (tail_ + 1) % capacity();
    ++size_;
    return true;
}

std::optional<T> poll() {
    if (empty()) {
        return std::nullopt;
    }
    std::optional<T> result = std::move(slots_[head_]);
    slots_[head_].reset();
    head_ = (head_ + 1) % capacity();
    --size_;
    return result;
}
```

逐行看：

1. 操作数组之前先检查满或空，避免覆盖和越界语义。
2. 写入发生在 `tail_`，读取发生在 `head_`。
3. `% capacity()` 让下标到末尾后回到 0。
4. 只有操作成功才修改 `size_`。
5. `std::optional<T>` 同时表达“有元素”和“队列为空”，不用伪造特殊整数。

## Java 关键代码

```java
boolean offer(T value) {
    Objects.requireNonNull(value, "value");
    if (isFull()) {
        return false;
    }
    elements[tail] = value;
    tail = (tail + 1) % elements.length;
    size++;
    return true;
}

T poll() {
    if (isEmpty()) {
        return null;
    }
    T value = (T) elements[head];
    elements[head] = null;
    head = (head + 1) % elements.length;
    size--;
    return value;
}
```

逐行看：

1. 这个 API 禁止存入 `null`，因此 `poll()` 返回 `null` 可以唯一表示空。
2. Java 不能直接创建泛型数组，所以内部使用 `Object[]`，读取时集中做一次类型转换。
3. 读取后把槽位置为 `null`，避免队列长期持有已出队对象，影响 GC。
4. 其余状态机和 C++ 版本完全相同。

## 为什么选 `size` 方案

区分满和空常见有三种做法：

1. 维护 `size`：可使用全部容量，最容易现场讲清楚；本 Demo 使用它。
2. 永远空一个槽：只用 `capacity - 1` 个位置，状态少一点。
3. 增加 `full` 标志：也能使用全部容量，但状态切换更容易写错。

面试时先说明选择，再保持整份实现一致。不要写到一半混用两种方案。
