# 03｜运行和观察

## Step 1：进入目录

```powershell
cd concept-demo-ring-buffer
```

## Step 2：运行 C++ 正确版

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic cpp/RingBufferDemo.cpp -o cpp/ring_buffer_demo.exe
./cpp/ring_buffer_demo.exe
```

预期输出：

```text
offer 10: true
offer 20: true
offer 30: true
offer 40 when full: false
poll: 10
offer 40 after one poll: true
poll sequence: 20 30 40
poll when empty: empty
all assertions passed
```

## Step 3：运行 Java 正确版

```powershell
javac -d java/out java/RingBufferDemo.java
java -cp java/out RingBufferDemo
```

预期输出与 C++ 版相同。

## Step 4：运行错误版

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic cpp/BadRingBufferDemo.cpp -o cpp/bad_ring_buffer_demo.exe
./cpp/bad_ring_buffer_demo.exe

javac -d java/out java/BadRingBufferDemo.java
java -cp java/out BadRingBufferDemo
```

两个错误版的预期核心输出：

```text
after filling: head=0, tail=0
empty says: true
poll result: empty, but 10/20/30 are still in the array
```

## 观察重点

1. 第四次 `offer` 返回 `false`，说明未读数据没有被静默覆盖。
2. 读出 `10` 后，`40` 能写入，说明空槽被复用。
3. 最终顺序是 `20 30 40`，说明回绕没有破坏 FIFO。
4. 错误版写满后 `head` 和 `tail` 同为 0，证明单凭二者相等无法判断空。

## 现象解释

- 看到 `offer 40 when full: false` → 容量边界有效。
- 看到 `offer 40 after one poll: true` → `tail` 已回绕到释放出的槽位。
- 看到 `20 30 40` → 物理数组顺序可以回绕，但逻辑队列顺序仍正确。
- 看到错误版把满判断为空 → 缺少一个状态来消除 `head == tail` 的歧义。
