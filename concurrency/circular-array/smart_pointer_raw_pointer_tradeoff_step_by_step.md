# C++ 智能指针和裸指针取舍任务树：什么时候 `.get()`

这份文档只解决一个核心疑惑：

```text
我明明知道 RAII / 作用域 / 自动释放，
为什么有时候代码还要把智能指针拆成裸指针来操作？
这是不是倒退？
trade-off 到底是什么？
```

先纠正一个词：

```text
RAII = Resource Acquisition Is Initialization
```

你说的 “RAIM” 大概率就是 RAII。它的核心不是“智能指针很高级”，而是：

```text
资源生命周期绑定到对象生命周期。
对象离开作用域，资源自动释放。
```

推荐提问模板：

```text
我现在只做 [SP?.?] 这一项。请你只解释这个点，先问我一个小问题，等我回答后再继续。不要提前讲后面的内容。
```

使用规则：

- [ ] 一次只读一个 checkbox。
- [ ] 不懂 ownership，就不要往 `.get()` 走。
- [ ] `.get()` 只是观察，不是接管。
- [ ] `release()` 是危险操作，必须单独讨论。
- [ ] 每个点都要回答：谁负责释放？

---

## 0. 总地图

这篇的主线：

```text
资源所有权
-> RAII
-> unique_ptr
-> shared_ptr
-> raw pointer
-> observer
-> .get()
-> release()
-> C API / 性能 / 接口边界
```

任务树：

- [ ] [SP0] 先问唯一问题：谁负责释放？
- [ ] [SP1] RAII 到底在保护什么？
- [ ] [SP2] `unique_ptr` 表示独占所有权
- [ ] [SP3] `shared_ptr` 表示共享所有权
- [ ] [SP4] 裸指针不一定拥有资源
- [ ] [SP5] `.get()` 是借用，不是转让
- [ ] [SP6] 什么时候函数参数应该用裸指针
- [ ] [SP7] 什么时候函数参数应该用引用
- [ ] [SP8] 什么时候函数参数应该用 `unique_ptr`
- [ ] [SP9] 什么时候函数参数应该用 `shared_ptr`
- [ ] [SP10] 什么时候要故意拆成裸指针操作
- [ ] [SP11] 什么时候绝对不要拆
- [ ] [SP12] `release()` 和 `.get()` 完全不是一回事
- [ ] [SP13] C API 边界怎么处理
- [ ] [SP14] 性能 trade-off 是什么
- [ ] [SP15] 面试回答模板

---

## [SP0] 先问唯一问题：谁负责释放？

目标：

- [ ] 你知道所有指针问题都先问 ownership。
- [ ] 你知道“能访问”和“负责释放”是两件事。
- [ ] 你知道裸指针最大的歧义就是看不出谁释放。

核心问题：

```text
这个指针指向的对象，最后谁 delete？
```

如果答案是：

```text
当前对象负责释放
```

那就需要 owner。

如果答案是：

```text
我只是临时用一下，不负责释放
```

那就是 observer。

问 CodeX：

```text
我现在只做 [SP0]。请你只围绕“谁负责释放”问我几个小例子，不要讲 unique_ptr/shared_ptr。
```

自测：

- [ ] 一个指针能访问对象，是否代表它负责释放对象？
- [ ] 裸指针能不能只是观察？
- [ ] 智能指针的核心是访问方便，还是 ownership 清楚？

DFS 小岔路：

- [ ] owner 和 observer 是什么区别？
- [ ] 为什么 C++ 里 ownership 比类型本身更重要？

---

## [SP1] RAII 到底在保护什么？

目标：

- [ ] 你知道 RAII 保护的是资源生命周期。
- [ ] 你知道作用域结束会自动清理。
- [ ] 你知道智能指针只是 RAII 的一种工具。

RAII 粗暴理解：

```text
资源交给一个对象管。
对象活着，资源活着。
对象死了，资源释放。
```

比如：

```cpp
{
    std::unique_ptr<int> p(new int(10));
} // p 离开作用域，自动 delete
```

问 CodeX：

```text
我现在只做 [SP1]。请你只用“钥匙和房间”的类比解释 RAII，不要讲 shared_ptr。
```

自测：

- [ ] RAII 是不是只用于内存？
- [ ] 文件句柄、锁、socket 能不能 RAII？
- [ ] RAII 解决的是忘记释放，还是算法复杂度？

DFS 小岔路：

- [ ] `lock_guard` 为什么也是 RAII？
- [ ] 析构函数在 RAII 里扮演什么角色？

---

## [SP2] `unique_ptr` 表示独占所有权

目标：

- [ ] 你知道 `unique_ptr` 只有一个 owner。
- [ ] 你知道不能复制，只能移动。
- [ ] 你知道 owner 销毁时资源销毁。

只看：

```cpp
std::unique_ptr<int> p = std::make_unique<int>(10);
```

含义：

```text
p 独占这个 int。
p 没了，这个 int 也没了。
```

问 CodeX：

```text
我现在只做 [SP2]。请你只讲 unique_ptr 的“独占所有权”，并问我为什么它不能复制。
```

自测：

- [ ] `unique_ptr` 能不能复制？
- [ ] `unique_ptr` 能不能 move？
- [ ] `unique_ptr` 离开作用域会发生什么？

DFS 小岔路：

- [ ] move 之后原来的 `unique_ptr` 还能不能用？
- [ ] 为什么 `unique_ptr` 通常比 `shared_ptr` 更优先？

---

## [SP3] `shared_ptr` 表示共享所有权

目标：

- [ ] 你知道多个 `shared_ptr` 可以共同拥有对象。
- [ ] 你知道最后一个 `shared_ptr` 销毁时对象才释放。
- [ ] 你知道共享所有权会带来成本和复杂度。

只看：

```cpp
std::shared_ptr<int> p = std::make_shared<int>(10);
std::shared_ptr<int> q = p;
```

含义：

```text
p 和 q 都拥有这个 int。
只有 p/q 都没了，int 才释放。
```

问 CodeX：

```text
我现在只做 [SP3]。请你只讲 shared_ptr 的共享所有权，并问我为什么它比 unique_ptr 更重。
```

自测：

- [ ] `shared_ptr` 复制时对象会不会复制？
- [ ] 引用计数大概记录什么？
- [ ] 最后一个 `shared_ptr` 没了会发生什么？

DFS 小岔路：

- [ ] `shared_ptr` 循环引用是什么？
- [ ] `weak_ptr` 是干什么的？

---

## [SP4] 裸指针不一定拥有资源

目标：

- [ ] 你知道裸指针可以只是 observer。
- [ ] 你知道裸指针的问题是语义不写在类型上。
- [ ] 你知道“裸指针出现”不一定是坏代码。

裸指针有两种可能：

```text
owner: 我负责 delete
observer: 我只是看一眼
```

现代 C++ 里，推荐：

```text
owner 用智能指针表达
observer 可以用裸指针或引用表达
```

问 CodeX：

```text
我现在只做 [SP4]。请你只讲“裸指针可以是观察者”，不要讲 release。
```

自测：

- [ ] `T* p` 是否一定要 `delete p`？
- [ ] `T* p` 是否一定代表 bad practice？
- [ ] 裸指针最大的缺点是什么？

DFS 小岔路：

- [ ] `observer_ptr` 是什么概念？
- [ ] 为什么很多底层 API 仍然用裸指针？

---

## [SP5] `.get()` 是借用，不是转让

目标：

- [ ] 你知道 `.get()` 返回智能指针内部的裸指针。
- [ ] 你知道 `.get()` 不改变 ownership。
- [ ] 你知道拿到 `.get()` 的人不能 `delete`。

只看：

```cpp
std::unique_ptr<Foo> owner = std::make_unique<Foo>();
Foo* raw = owner.get();
```

含义：

```text
owner 仍然负责释放 Foo。
raw 只是临时借用。
raw 不能 delete。
raw 不能比 owner 活得更久。
```

问 CodeX：

```text
我现在只做 [SP5]。请你只讲 `.get()` 是借用，不是转让。用“房东和临时访客”的类比。
```

自测：

- [ ] `.get()` 后 owner 还拥有对象吗？
- [ ] `raw` 能不能 `delete`？
- [ ] `raw` 能不能保存到长期成员变量里？

DFS 小岔路：

- [ ] `.get()` 得到的指针什么时候悬空？
- [ ] `.get()` 和 `release()` 差在哪里？

---

## [SP6] 什么时候函数参数应该用裸指针

目标：

- [ ] 你知道函数不接管 ownership 时可以用裸指针。
- [ ] 你知道裸指针参数可以表达“可为空”。
- [ ] 你知道函数不能保存这个指针长期使用。

适合：

```cpp
void draw(const Widget* w);
```

含义：

```text
draw 只是临时看一下 Widget。
draw 不负责释放。
w 可以是 nullptr。
```

问 CodeX：

```text
我现在只做 [SP6]。请你只讲函数参数为什么有时用 `T*`，重点是“不拥有 + 可以为空”。
```

自测：

- [ ] `T*` 参数是否表示函数要 delete？
- [ ] 如果参数可以为空，引用合适吗？
- [ ] 函数能不能把这个裸指针存起来以后用？

DFS 小岔路：

- [ ] `const T*` 和 `T*` 差在哪里？
- [ ] `nullptr` 在接口语义里代表什么？

---

## [SP7] 什么时候函数参数应该用引用

目标：

- [ ] 你知道引用表达“不为空”。
- [ ] 你知道引用通常也是 non-owning。
- [ ] 你知道只读用 `const T&`。

适合：

```cpp
void process(const Widget& w);
```

含义：

```text
process 只是借用。
w 必须存在。
process 不负责释放。
```

问 CodeX：

```text
我现在只做 [SP7]。请你只讲参数用引用时表达什么：不为空、不接管所有权。
```

自测：

- [ ] 引用能不能是 nullptr？
- [ ] `const T&` 是否拥有对象？
- [ ] 如果参数可选，引用合适吗？

DFS 小岔路：

- [ ] `T&` 和 `T*` 怎么选？
- [ ] 为什么不要为了“安全”到处传 `shared_ptr`？

---

## [SP8] 什么时候函数参数应该用 `unique_ptr`

目标：

- [ ] 你知道参数用 `unique_ptr` 通常表示 ownership 转移。
- [ ] 你知道调用方要 `std::move`。
- [ ] 你知道函数接收后负责管理生命周期。

适合：

```cpp
void set_child(std::unique_ptr<Node> child);
```

调用：

```cpp
auto child = std::make_unique<Node>();
set_child(std::move(child));
```

含义：

```text
child 的所有权转给 set_child。
调用后原来的 child 不再拥有对象。
```

问 CodeX：

```text
我现在只做 [SP8]。请你只讲为什么函数参数是 unique_ptr 时，通常表示所有权转移。
```

自测：

- [ ] 调用时为什么要 `std::move`？
- [ ] 函数拿到 `unique_ptr` 后谁负责释放？
- [ ] 如果函数只是读一下对象，应该传 `unique_ptr` 吗？

DFS 小岔路：

- [ ] `unique_ptr<T>&` 什么时候用？
- [ ] `const unique_ptr<T>&` 为什么经常不是好接口？

---

## [SP9] 什么时候函数参数应该用 `shared_ptr`

目标：

- [ ] 你知道参数用 `shared_ptr` 表示函数可能参与共享 ownership。
- [ ] 你知道如果只是临时读，不该强行传 `shared_ptr`。
- [ ] 你知道 `shared_ptr` 会增加引用计数成本。

适合：

```cpp
void register_listener(std::shared_ptr<Listener> listener);
```

含义：

```text
register_listener 可能要保存 listener。
它需要延长对象生命周期。
所以它拿 shared_ptr。
```

不适合：

```cpp
void print(const std::shared_ptr<Widget>& w);
```

如果只是打印，通常更像：

```cpp
void print(const Widget& w);
```

问 CodeX：

```text
我现在只做 [SP9]。请你只讲什么时候参数应该是 shared_ptr：函数要共享并延长生命周期。
```

自测：

- [ ] `shared_ptr` 参数是否暗示共享 ownership？
- [ ] 如果函数只是读对象，是否一定要传 `shared_ptr`？
- [ ] 保存到异步任务里时为什么可能需要 `shared_ptr`？

DFS 小岔路：

- [ ] `shared_ptr<T>` 和 `const shared_ptr<T>&` 参数差别是什么？
- [ ] 异步回调为什么常见 `shared_ptr`？

---

## [SP10] 什么时候要故意拆成裸指针操作

目标：

- [ ] 你知道拆成裸指针通常是为了表达“不接管 ownership”。
- [ ] 你知道 `.get()` 适合短期调用底层函数。
- [ ] 你知道真正 owner 仍然必须活着。

典型场景：

```cpp
std::unique_ptr<Buffer> buf = std::make_unique<Buffer>();

low_level_write(buf.get());
```

如果 `low_level_write` 的语义是：

```text
只在函数调用期间使用 Buffer
不保存指针
不 delete 指针
```

那 `.get()` 是合理的。

问 CodeX：

```text
我现在只做 [SP10]。请你只讲什么时候可以把智能指针 `.get()` 成裸指针：短期借用、不保存、不释放。
```

自测：

- [ ] `.get()` 之后谁还是 owner？
- [ ] 被调用函数能不能保存这个裸指针？
- [ ] 被调用函数能不能 delete 这个裸指针？

DFS 小岔路：

- [ ] 为什么底层函数不直接收 `unique_ptr`？
- [ ] 为什么 `.get()` 有时能让接口更清楚？

---

## [SP11] 什么时候绝对不要拆

目标：

- [ ] 你知道裸指针不能比 owner 活得更久。
- [ ] 你知道异步、缓存、成员变量保存 raw pointer 很危险。
- [ ] 你知道一旦要延长生命周期，就不能只传 raw pointer。

危险例子：

```cpp
class Worker {
private:
    Foo* foo;

public:
    void set(Foo* p) {
        foo = p; // 危险：谁保证 p 以后还活着？
    }
};
```

如果 `Worker` 要长期保存对象，应该重新设计 ownership。

问 CodeX：

```text
我现在只做 [SP11]。请你只讲为什么把 `.get()` 得到的裸指针存进成员变量很危险。
```

自测：

- [ ] raw pointer 能不能长期保存？
- [ ] 如果保存，谁保证对象还活着？
- [ ] 异步线程里保存 `.get()` 为什么危险？

DFS 小岔路：

- [ ] 长期保存应该用 `shared_ptr` 还是 `weak_ptr`？
- [ ] 如果 owner 生命周期天然更长，保存 raw pointer 是否一定错？

---

## [SP12] `release()` 和 `.get()` 完全不是一回事

目标：

- [ ] 你知道 `.get()` 不放弃 ownership。
- [ ] 你知道 `release()` 会放弃 ownership。
- [ ] 你知道 `release()` 后必须有人接手释放。

`.get()`：

```cpp
Foo* p = owner.get();
```

含义：

```text
owner 还拥有对象。
p 只是观察。
```

`release()`：

```cpp
Foo* p = owner.release();
```

含义：

```text
owner 不再拥有对象。
p 现在必须交给别人管理。
如果没人 delete，会泄漏。
```

问 CodeX：

```text
我现在只做 [SP12]。请你只讲 `.get()` 和 `release()` 的区别，并让我判断几个例子会不会泄漏。
```

自测：

- [ ] `.get()` 后智能指针还会释放对象吗？
- [ ] `release()` 后智能指针还会释放对象吗？
- [ ] `release()` 后如果没人接管会怎样？

DFS 小岔路：

- [ ] `reset()` 是什么？
- [ ] 什么时候才应该用 `release()`？

---

## [SP13] C API 边界怎么处理

目标：

- [ ] 你知道很多 C API 只认识裸指针。
- [ ] 你知道要看 C API 是否接管 ownership。
- [ ] 你知道不同 ownership 语义对应不同写法。

场景 1：C API 只借用

```cpp
c_api_use(ptr.get());
```

要求：

```text
C API 不保存
C API 不释放
```

场景 2：C API 接管

```cpp
c_api_take(ptr.release());
```

要求：

```text
C API 承诺以后会释放
否则泄漏
```

场景 3：C API 返回资源

```cpp
RawHandle* h = c_api_create();
std::unique_ptr<RawHandle, Deleter> owner(h);
```

问 CodeX：

```text
我现在只做 [SP13]。请你只讲 C API 边界：借用用 get，接管用 release，返回资源要包回智能指针。
```

自测：

- [ ] C API 只借用时用 `.get()` 还是 `release()`？
- [ ] C API 接管时用 `.get()` 会怎样？
- [ ] C API 返回裸资源后为什么要立刻包进 RAII？

DFS 小岔路：

- [ ] custom deleter 是什么？
- [ ] `unique_ptr<FILE, decltype(&fclose)>` 是什么模式？

---

## [SP14] 性能 trade-off 是什么

目标：

- [ ] 你知道 `unique_ptr` 基本没有引用计数成本。
- [ ] 你知道 `shared_ptr` 有引用计数成本。
- [ ] 你知道为了“只读一下”传 `shared_ptr` 可能会污染接口语义。

粗略理解：

```text
unique_ptr: ownership 清楚，成本很低
shared_ptr: ownership 共享，但有引用计数和语义成本
raw pointer/reference: 不拥有，轻，但要求生命周期外部保证
```

真正的 trade-off：

```text
智能指针让 ownership 明确
裸指针/引用让 non-owning 调用轻量
代价是你必须保证 owner 活得够久
```

问 CodeX：

```text
我现在只做 [SP14]。请你只讲为什么“到处传 shared_ptr”不是好习惯，重点是语义和引用计数成本。
```

自测：

- [ ] `shared_ptr` 拷贝会不会动引用计数？
- [ ] 只读函数需要延长对象生命周期吗？
- [ ] raw pointer/reference 的前提是什么？

DFS 小岔路：

- [ ] shared_ptr 的引用计数是不是线程安全？
- [ ] shared_ptr 管理的对象本身是不是线程安全？

---

## [SP15] 面试回答模板

目标：

- [ ] 你能解释为什么用智能指针。
- [ ] 你能解释为什么有时拆成裸指针。
- [ ] 你能解释 `.get()`、`release()`、引用、`shared_ptr` 参数的区别。

短答案：

```text
智能指针主要用来表达和管理 ownership，配合 RAII 自动释放资源。
但不是所有函数都应该接收智能指针。
如果函数只是临时使用对象，不负责释放，也不保存指针，那么传引用或裸指针更清楚。
这时从 unique_ptr/shared_ptr 调 `.get()` 得到裸指针是合理的，因为 ownership 没有转移，owner 仍然负责释放。
如果要转移 ownership，才考虑传 unique_ptr 或调用 release 给接管方。
如果要共享并延长生命周期，才考虑 shared_ptr。
核心 trade-off 是：智能指针表达 ownership，裸指针/引用表达 non-owning observer；拆成裸指针可以降低耦合和成本，但必须保证生命周期。
```

问 CodeX：

```text
我现在只做 [SP15]。请你模拟面试官，围绕“为什么智能指针有时还要 get 成裸指针”一次只追问一个问题。
```

自测：

- [ ] 你能一句话解释 RAII。
- [ ] 你能一句话解释 `.get()`。
- [ ] 你能一句话解释 `release()`。
- [ ] 你能说出什么时候传 `T*`。
- [ ] 你能说出什么时候传 `T&`。
- [ ] 你能说出什么时候传 `unique_ptr`。
- [ ] 你能说出什么时候传 `shared_ptr`。

DFS 小岔路：

- [ ] 为什么 `const unique_ptr<T>&` 经常不是好接口？
- [ ] 为什么异步回调常用 `shared_ptr` 或 `weak_ptr`？
- [ ] 为什么 C API 边界最容易出 ownership bug？

---

## 最小决策表

| 你想表达什么 | 推荐参数 |
|---|---|
| 只是借用，不能为空 | `T&` / `const T&` |
| 只是借用，可以为空 | `T*` / `const T*` |
| 转移独占所有权 | `std::unique_ptr<T>` |
| 共享并延长生命周期 | `std::shared_ptr<T>` |
| 观察 shared 对象但不延长生命周期 | `std::weak_ptr<T>` |
| 临时给 C API 借用 | `ptr.get()` |
| 把所有权交给 C API | `ptr.release()`，并确认 C API 会释放 |

---

## 结束条件

你不需要一次勾完。

真正完成这篇文档的标准是：

- [ ] 你每次看到指针，第一反应是问“谁负责释放”。
- [ ] 你知道 `.get()` 不转移 ownership。
- [ ] 你知道 `release()` 会转移 ownership。
- [ ] 你知道函数只是借用时，不必强行接收智能指针。
- [ ] 你知道长期保存、异步使用时，裸指针危险。
- [ ] 你能说清楚智能指针和裸指针的 trade-off。

