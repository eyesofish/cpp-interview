# 04｜Bug vs Fix：`head == tail` 到底是空还是满

## 错误版本

错误版用下面一条规则判断空：

```cpp
bool empty() const {
    return head_ == tail_;
}
```

它还允许写满全部 3 个槽。第三次写入后，`tail` 从 2 回绕到 0，恰好再次等于 `head`。数组明明装着 `10/20/30`，程序却说队列为空。

运行结果：

```text
after filling: head=0, tail=0
empty says: true
poll result: empty, but 10/20/30 are still in the array
```

为什么错：`head == tail` 对应了两种物理状态——一个元素都没有，或者刚好写满一圈。现有状态不足以区分它们。

## 正确版本

增加 `size` 并让它参与所有满空判断：

```cpp
bool empty() const { return size_ == 0; }
bool full() const { return size_ == capacity(); }
```

每次成功写入后 `++size_`，每次成功读取后 `--size_`。这样即使 `head == tail`，`size` 仍能明确告诉我们是空还是满。

运行结果：

```text
offer 40 when full: false
poll: 10
offer 40 after one poll: true
poll sequence: 20 30 40
poll when empty: empty
all assertions passed
```

## 最小 diff

```diff
 class RingBuffer {
     size_t head_ = 0;
     size_t tail_ = 0;
+    size_t size_ = 0;
 };

-bool empty() const { return head_ == tail_; }
+bool empty() const { return size_ == 0; }
+bool full() const { return size_ == capacity(); }

 bool offer(T value) {
+    if (full()) return false;
     slots_[tail_] = std::move(value);
     tail_ = (tail_ + 1) % capacity();
+    ++size_;
     return true;
 }

 std::optional<T> poll() {
     if (empty()) return std::nullopt;
     // 取出 head 指向的值
     head_ = (head_ + 1) % capacity();
+    --size_;
 }
```

真正的修复不是“多写一个变量”本身，而是建立并维护 `0 <= size <= capacity` 这个不变量。

## 一句话总结

当两个不同状态长得一样时，必须增加状态信息，不能靠猜。
