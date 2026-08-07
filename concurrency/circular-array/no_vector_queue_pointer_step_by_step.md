# C++ 不用 vector 手搓 `MyQueue`：指针版任务树

这份文档是给多轮对话用的，不是给你一次读完的。

你的目标不是“背完整类”，而是每次解决一个小疑惑，最后自然拼出：

```cpp
class MyQueue {
    // int* + new[] + delete[] + 环形数组
};
```

推荐提问模板：

```text
我现在只做 [P?.?] 这一项。请你只解释这个点，先问我一个小问题，等我回答后再继续。不要提前讲后面的内容。
```

使用规则：

- [ ] 一次只读一个 checkbox。
- [ ] 不懂当前点，不进入下一个点。
- [ ] 如果被一个细节卡住，就在当前节点 DFS。
- [ ] 不准一上来让 CodeX 直接重写完整代码。
- [ ] 只有到 `[P11]` 时，才看最终 `MyQueue` 类。

---

## 0. 总地图

不用 `vector` 时，你要多处理一层“内存管理”。

任务树：

- [ ] [P0] 先知道最终 `MyQueue` 要有哪些成员
- [ ] [P1] 只理解 `int* data`
- [ ] [P2] 只理解 `new int[k]`
- [ ] [P3] 只理解 `delete[] data`
- [ ] [P4] 写成员变量
- [ ] [P5] 写构造函数
- [ ] [P6] 写析构函数
- [ ] [P7] 禁止复制，避免重复释放
- [ ] [P8] 写 `empty/full`
- [ ] [P9] 写 `push/front/pop`
- [ ] [P10] 手推裸指针版状态
- [ ] [P11] 最终组装成 `class MyQueue`
- [ ] [P12] 再看 `unique_ptr<int[]>`
- [ ] [P13] 面试时怎么回答“要不要用智能指针”

---

## [P0] 先知道最终 `MyQueue` 要有哪些成员

目标：

- [ ] 你知道不用 `vector` 时底层数组由 `int*` 表示。
- [ ] 你知道环形队列仍然需要 `head/tail/size`。
- [ ] 你知道多出来的难点是内存释放。

最终成员大概是：

```cpp
int* data;
int cap;
int head;
int tail;
int size_;
```

含义：

```text
data: 指向堆上的 int 数组
cap: 数组容量
head: 当前队头下标
tail: 下一个插入位置
size_: 当前元素数量
```

问 CodeX：

```text
我现在只做 [P0]。请你只问我这五个成员分别负责什么，不要写函数。
```

自测：

- [ ] `data` 是数组本身，还是指向数组起点的指针？
- [ ] `tail` 是最后一个元素，还是下一个插入位置？
- [ ] `size_` 是容量，还是当前元素数量？

DFS 小岔路：

- [ ] 为什么变量叫 `size_`，不叫 `size`？
- [ ] `cap` 和 `size_` 为什么不能混？

---

## [P1] 只理解 `int* data`

目标：

- [ ] 你知道 `int*` 是指针。
- [ ] 你知道它可以指向一段连续 `int` 空间。
- [ ] 你知道 `data[i]` 可以访问第 `i` 个元素。

只看：

```cpp
int* data;
```

这句话只是声明一个指针，还没有数组。

问 CodeX：

```text
我现在只做 [P1]。请你只讲 int* data 是什么，先不要讲 new/delete，也不要讲队列。
```

自测：

- [ ] `data` 自己是不是一个 `int`？
- [ ] `data` 里存的是元素值，还是地址？
- [ ] 没有初始化的 `data` 能不能直接 `data[0] = 10`？

DFS 小岔路：

- [ ] `data[i]` 和 `*(data + i)` 是什么关系？
- [ ] 指针变量本身占多大？

---

## [P2] 只理解 `new int[k]`

目标：

- [ ] 你知道 `new int[k]` 会在堆上申请数组。
- [ ] 你知道返回值是数组第一个元素的地址。
- [ ] 你知道申请后才能用 `data[i]`。

只敲：

```cpp
int* data = new int[5];
data[0] = 10;
data[1] = 20;
```

问 CodeX：

```text
我现在只做 [P2]。请你只讲 `new int[5]` 做了什么，并让我画出 data 指向 5 个格子的图。
```

自测：

- [ ] `new int[5]` 申请了几个 `int`？
- [ ] `data` 指向第几个格子？
- [ ] 为什么这里不用 `vector<int>`？

DFS 小岔路：

- [ ] 堆和栈有什么区别？
- [ ] `new int[5]` 会不会自动知道你的队列里有几个有效元素？
- [ ] `new int[5]` 和 `int arr[5]` 有什么区别？

---

## [P3] 只理解 `delete[] data`

目标：

- [ ] 你知道 `new[]` 必须配 `delete[]`。
- [ ] 你知道不能写成 `delete data`。
- [ ] 你知道忘记释放会内存泄漏。

只看配对：

```cpp
int* data = new int[5];

delete[] data;
```

问 CodeX：

```text
我现在只做 [P3]。请你只讲为什么 `new int[5]` 要配 `delete[] data`，不要讲智能指针。
```

自测：

- [ ] `new[]` 对应什么释放方式？
- [ ] `new` 单个对象对应什么释放方式？
- [ ] 为什么数组释放要带 `[]`？

DFS 小岔路：

- [ ] 忘记 `delete[]` 会怎样？
- [ ] 重复 `delete[]` 同一块内存会怎样？
- [ ] `delete[] nullptr` 安全吗？

---

## [P4] 写成员变量

目标：

- [ ] 你能写出裸指针队列的状态。
- [ ] 你不在这个节点写函数。

只敲：

```cpp
class MyQueue {
private:
    int* data;
    int cap;
    int head;
    int tail;
    int size_;
};
```

问 CodeX：

```text
我现在只做 [P4]。请你只检查这些成员变量够不够实现固定容量队列，不要写构造函数。
```

自测：

- [ ] 哪个变量负责底层数组？
- [ ] 哪个变量负责容量？
- [ ] 哪个变量负责队头？
- [ ] 哪个变量负责下一个插入位置？
- [ ] 哪个变量负责当前元素数量？

DFS 小岔路：

- [ ] 为什么不需要 `rearValue`？
- [ ] 为什么不需要每次 copy array？

---

## [P5] 写构造函数

目标：

- [ ] 你知道构造函数负责申请数组。
- [ ] 你知道所有状态必须初始化。
- [ ] 你知道 `head` 和 `tail` 初始都在 0。

只敲：

```cpp
explicit MyQueue(int k)
    : data(new int[k]),
      cap(k),
      head(0),
      tail(0),
      size_(0) {
}
```

问 CodeX：

```text
我现在只做 [P5]。请你只检查这个构造函数。每个初始化项是什么意思？一次只问我一个。
```

自测：

- [ ] `data(new int[k])` 做什么？
- [ ] `cap(k)` 保存什么？
- [ ] 为什么 `head = 0`？
- [ ] 为什么 `tail = 0`？
- [ ] 为什么 `size_ = 0`？

DFS 小岔路：

- [ ] 如果 `k <= 0` 怎么办？
- [ ] 初始化列表和在函数体里赋值有什么区别？

---

## [P6] 写析构函数

目标：

- [ ] 你知道队列对象销毁时要释放数组。
- [ ] 你知道析构函数名字前面有 `~`。
- [ ] 你知道这里必须写 `delete[]`。

只敲：

```cpp
~MyQueue() {
    delete[] data;
}
```

问 CodeX：

```text
我现在只做 [P6]。请你只讲析构函数什么时候被调用，以及为什么这里要 delete[] data。
```

自测：

- [ ] 析构函数有没有返回值？
- [ ] 析构函数需要手动调用吗？
- [ ] 为什么不能写 `delete data`？

DFS 小岔路：

- [ ] 如果构造函数里申请失败会怎样？
- [ ] 如果 `data` 是 `nullptr` 会怎样？

---

## [P7] 禁止复制，避免重复释放

目标：

- [ ] 你知道默认复制裸指针很危险。
- [ ] 你知道两个对象指向同一段数组会重复释放。
- [ ] 你知道初学版可以直接禁用复制。

只敲：

```cpp
MyQueue(const MyQueue&) = delete;
MyQueue& operator=(const MyQueue&) = delete;
```

问 CodeX：

```text
我现在只做 [P7]。请你用 q1/q2 的例子解释为什么裸指针队列默认复制会重复 delete[]。
```

自测：

- [ ] `MyQueue q2 = q1;` 默认会复制数组内容，还是只复制指针地址？
- [ ] 为什么两个对象析构时会出问题？
- [ ] `= delete` 表示什么？

DFS 小岔路：

- [ ] 如果必须支持复制，什么是深拷贝？
- [ ] 移动构造和拷贝构造有什么区别？

---

## [P8] 写 `empty/full`

目标：

- [ ] 你能写空判断。
- [ ] 你能写满判断。
- [ ] 你知道这和 `vector` 版一样。

只敲：

```cpp
bool empty() const {
    return size_ == 0;
}

bool full() const {
    return size_ == cap;
}
```

问 CodeX：

```text
我现在只做 [P8]。请你只检查 empty/full，问我为什么判断依据是 size_。
```

自测：

- [ ] 空队列时 `size_` 是多少？
- [ ] 满队列时 `size_` 等于什么？
- [ ] 为什么不用数组里的旧值判断？

DFS 小岔路：

- [ ] 为什么函数后面加 `const`？
- [ ] 没有 `size_` 可不可以？

---

## [P9] 写 `push/front/pop`

目标：

- [ ] 你知道三个函数都只操作指针数组和下标。
- [ ] 你知道裸指针版的环形逻辑和 `vector` 版相同。
- [ ] 你知道 `data[tail]` 和 `data[head]` 都来自 `int* data`。

### [P9.1] 只写 `push`

只敲：

```cpp
if (full()) {
    return false;
}

data[tail] = value;
tail = (tail + 1) % cap;
size_++;
return true;
```

问 CodeX：

```text
我现在只做 [P9.1]。请你只检查裸指针版 push。为什么 data[tail] 可以像数组一样用？
```

### [P9.2] 只写 `front`

只敲：

```cpp
if (empty()) {
    return -1;
}

return data[head];
```

问 CodeX：

```text
我现在只做 [P9.2]。请你只讲 front。为什么它只读 data[head]，不移动 head？
```

### [P9.3] 只写 `pop`

只敲：

```cpp
if (empty()) {
    return false;
}

head = (head + 1) % cap;
size_--;
return true;
```

问 CodeX：

```text
我现在只做 [P9.3]。请你只讲 pop。为什么 pop 不 delete 单个元素，也不移动数组内容？
```

自测：

- [ ] `push` 移动 `tail`。
- [ ] `front` 不移动任何下标。
- [ ] `pop` 移动 `head`。
- [ ] 三个函数都不 copy array。

DFS 小岔路：

- [ ] 如果 `pop` 要返回元素怎么办？
- [ ] 如果队列能存 `-1`，`front` 返回 `-1` 有什么问题？

---

## [P10] 手推裸指针版状态

目标：

- [ ] 你能把指针内存管理和队列逻辑分开。
- [ ] 你知道 `data` 指向数组起点，`head/tail` 是数组下标。

容量设为 `4`，手推：

```text
push 10
push 20
pop
push 30
push 40
push 50
```

每一步写：

```text
head = ?
tail = ?
size_ = ?
逻辑队列 = ?
```

问 CodeX：

```text
我现在只做 [P10]。请你一次只给我一个操作，让我手推 head/tail/size_/逻辑队列。
```

自测：

- [ ] 你能说出 `data` 本身没有移动。
- [ ] 你能说出元素没有整体搬家。
- [ ] 你能推到 `tail` 绕回 0。

DFS 小岔路：

- [ ] 旧格子里的值为什么不用清？
- [ ] 什么时候会 `full()`？

---

## [P11] 最终组装成 `class MyQueue`

目标：

- [ ] 你前面的节点都能单独解释。
- [ ] 你现在才看完整类。
- [ ] 你能指出每一段来自哪个 checkbox。

最终裸指针版：

```cpp
class MyQueue {
private:
    int* data;
    int cap;
    int head;
    int tail;
    int size_;

public:
    explicit MyQueue(int k)
        : data(k > 0 ? new int[k] : nullptr),
          cap(k > 0 ? k : 0),
          head(0),
          tail(0),
          size_(0) {
    }

    ~MyQueue() {
        delete[] data;
    }

    MyQueue(const MyQueue&) = delete;
    MyQueue& operator=(const MyQueue&) = delete;

    bool push(int value) {
        if (full()) {
            return false;
        }

        data[tail] = value;
        tail = (tail + 1) % cap;
        size_++;
        return true;
    }

    bool pop() {
        if (empty()) {
            return false;
        }

        head = (head + 1) % cap;
        size_--;
        return true;
    }

    int front() const {
        if (empty()) {
            return -1;
        }

        return data[head];
    }

    bool empty() const {
        return size_ == 0;
    }

    bool full() const {
        return size_ == cap;
    }

    int size() const {
        return size_;
    }

    int capacity() const {
        return cap;
    }
};
```

问 CodeX：

```text
我现在只做 [P11]。请你不要重写代码，只让我把这个 MyQueue 的每一段对应回 P4-P9 的哪个节点。
```

自测：

- [ ] 成员变量来自 `[P4]`。
- [ ] 构造函数来自 `[P5]`。
- [ ] 析构函数来自 `[P6]`。
- [ ] 禁止复制来自 `[P7]`。
- [ ] `empty/full` 来自 `[P8]`。
- [ ] `push/front/pop` 来自 `[P9]`。

DFS 小岔路：

- [ ] `k <= 0` 时这个类怎么表现？
- [ ] 为什么 `data` 为 `nullptr` 时不能 `push`？
- [ ] 要不要把 `cap == 0` 的情况单独处理？

---

## [P12] 再看 `unique_ptr<int[]>`

目标：

- [ ] 你知道智能指针可以自动释放数组。
- [ ] 你知道 `unique_ptr<int[]>` 不是 `vector`。
- [ ] 你知道队列逻辑不变，只是内存管理变安全。

把成员变量：

```cpp
int* data;
```

换成：

```cpp
std::unique_ptr<int[]> data;
```

把构造里的申请：

```cpp
data(new int[k])
```

换成：

```cpp
data(std::make_unique<int[]>(k))
```

然后不需要手写：

```cpp
delete[] data;
```

问 CodeX：

```text
我现在只做 [P12]。请你只讲 unique_ptr<int[]> 替代 int* 后，哪些代码变了，哪些环形队列逻辑不变。
```

自测：

- [ ] `unique_ptr<int[]>` 会不会帮你扩容？
- [ ] `unique_ptr<int[]>` 会不会帮你维护 `size_`？
- [ ] `data[tail]` 还能不能用？
- [ ] 还需不需要手写析构函数？

DFS 小岔路：

- [ ] 为什么不是 `shared_ptr`？
- [ ] `unique_ptr<int[]>` 和 `vector<int>` 有什么区别？

---

## [P13] 面试时怎么回答“要不要用智能指针”

目标：

- [ ] 你能说出裸指针版为什么符合手搓题。
- [ ] 你能说出现代 C++ 为什么更推荐 `unique_ptr`。
- [ ] 你不会乱用 `shared_ptr`。

推荐回答：

```text
如果题目要求完全手动实现底层数组，我会用 int*，构造函数 new[]，析构函数 delete[]，并禁用拷贝避免重复释放。
如果允许现代 C++ 工具，我更倾向用 unique_ptr<int[]> 管理数组生命周期。它不是容器，不会替我扩容，也不会替我维护队列 size，只是自动释放内存。
这里不需要 shared_ptr，因为队列应该独占底层数组。
```

问 CodeX：

```text
我现在只做 [P13]。请你模拟面试官，围绕“为什么不用 vector、为什么可以用或不用 unique_ptr”一次只追问一个问题。
```

自测：

- [ ] 你能解释 `int* + new[] + delete[]`。
- [ ] 你能解释为什么禁用复制。
- [ ] 你能解释 `unique_ptr<int[]>` 只管释放，不管队列逻辑。
- [ ] 你能解释为什么不用 `shared_ptr`。

DFS 小岔路：

- [ ] 如果面试官要求支持复制怎么办？
- [ ] 如果面试官要求线程安全怎么办？
- [ ] 如果面试官要求扩容怎么办？

---

## 结束条件

你不需要一次完成。

真正完成这篇文档的标准是：

- [ ] 你能从 `[P9.1] push` 讲回 `[P2] new int[k]`。
- [ ] 你能从 `[P6] 析构` 讲清楚为什么要 `delete[]`。
- [ ] 你能从 `[P7]` 讲清楚为什么默认复制危险。
- [ ] 你能独立写出 `[P11] MyQueue`。
- [ ] 你能回答“裸指针版”和“unique_ptr 版”分别适合什么场景。

