# 傻瓜教程：自己手敲一遍 `std::thread(&Worker::Run, this)`

这份教程不是给你“看懂就算了”的。

这份教程的目标是：

你**自己手敲一遍**，然后真的明白这句代码到底在干什么：

```cpp
std::thread(&Worker::Run, this)
```

你先别急着想什么“成员函数指针”“对象模型”。

先把它当成一句人话：

```cpp
开一个新线程，让当前这个 Worker 对象去执行自己的 Run()
```

下面你就照着敲。

---

## 第 0 步：你先知道今天只学 1 句

今天最重要的不是线程理论。

今天只学这句：

```cpp
std::thread(&Worker::Run, this)
```

你只要最后能回答下面 6 个问题，就算学会了：

1. `&Worker::Run` 是什么
2. `this` 是什么
3. 为什么这两个要一起给 `std::thread`
4. 新线程真正执行时，近似等于什么
5. 为什么 `Run()` 里能访问 `id_`
6. 为什么一定要 `join()`

---

## 第 1 步：新建一个文件

文件名就叫：

```text
thread_member_demo.cpp
```

你现在不要复制整份代码。

你要**自己一段一段敲**。

这样你脑子才会跟上。

---

## 第 2 步：先敲最上面的 3 个头文件

先输入：

```cpp
#include <iostream>
#include <string>
#include <thread>
```

先别往下冲。

你先知道它们分别干什么：

- `<iostream>`：为了 `std::cout`
- `<string>`：为了 `std::string`
- `<thread>`：为了 `std::thread`

---

## 第 3 步：先搭一个最小类壳子

继续敲：

```cpp
class Worker {
public:
    explicit Worker(int id) : id_(id) {
    }

private:
    int id_;
};
```

你现在先停一下，确认你自己敲的是这个结构：

- 有一个类：`Worker`
- 有一个成员变量：`int id_`
- 有一个构造函数：`Worker(int id)`

这句：

```cpp
explicit Worker(int id) : id_(id) {
}
```

你先把它理解成：

“创建对象时，把传进来的 `id` 存到对象自己的 `id_` 里”

比如以后你写：

```cpp
Worker w(7);
```

那这个对象里的 `id_` 就是 `7`。

---

## 第 4 步：给它加一个最核心的成员函数 `Run`

在 `private:` 下面，`int id_;` 前面，加上：

```cpp
    void Run() {
        std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
    }
```

现在你的类应该变成：

```cpp
class Worker {
public:
    explicit Worker(int id) : id_(id) {
    }

private:
    void Run() {
        std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
    }

    int id_;
};
```

这里你只要看懂一件事：

`Run()` 里面直接用了 `id_`。

为什么能直接用？

因为 `Run()` 是这个类的成员函数，`id_` 是这个类的成员变量。

你可以粗暴理解成：

```cpp
id_
```

其实就是：

```cpp
this->id_
```

只是平时可以省略不写。

---

## 第 5 步：加一个启动线程的函数

现在在 `public:` 下面，加这个函数：

```cpp
    void Start() {
        std::thread t(&Worker::Run, this); // 成员函数 + 当前对象
        t.join(); // 等线程跑完
    }
```

现在你的类完整应该是：

```cpp
class Worker {
public:
    explicit Worker(int id) : id_(id) {
    }

    void Start() {
        std::thread t(&Worker::Run, this); // 成员函数 + 当前对象
        t.join(); // 等线程跑完
    }

private:
    void Run() {
        std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
    }

    int id_;
};
```

这就是今天的主角。

先别管高级解释。

你现在先强行记住这句人话：

```cpp
std::thread(&Worker::Run, this)
```

意思就是：

“创建一个新线程，让当前这个对象去执行自己的 `Run()`。”

---

## 第 6 步：先把 `main` 补上

在类的后面继续敲：

```cpp
int main() {
    Worker w(7);
    w.Start();
    return 0;
}
```

到这里，完整代码应该是：

```cpp
#include <iostream>
#include <string>
#include <thread>

class Worker {
public:
    explicit Worker(int id) : id_(id) {
    }

    void Start() {
        std::thread t(&Worker::Run, this); // 成员函数 + 当前对象
        t.join(); // 等线程跑完
    }

private:
    void Run() {
        std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
    }

    int id_;
};

int main() {
    Worker w(7);
    w.Start();
    return 0;
}
```

---

## 第 7 步：编译运行

如果你在当前目录用 `g++`，敲：

```powershell
g++ -std=c++17 -Wall -Wextra -pthread thread_member_demo.cpp -o thread_member_demo.exe
.\thread_member_demo.exe
```

你大概率会看到类似输出：

```text
Run() is executing in a new thread. id_ = 7
```

如果你输出里看到 `7`，说明这件事成立了：

新线程执行的是 `w` 这个对象的 `Run()`，所以它访问到了这个对象里的 `id_`。

---

## 第 8 步：现在开始拆最关键那一句

你就盯着这句：

```cpp
std::thread t(&Worker::Run, this);
```

拆开成 4 小块：

### 第 1 块：`std::thread`

意思：

“创建一个线程对象”

### 第 2 块：`t`

意思：

“这个线程对象的名字叫 `t`”

### 第 3 块：`&Worker::Run`

意思：

“要执行的是 `Worker` 这个类里的成员函数 `Run`”

### 第 4 块：`this`

意思：

“执行这个成员函数时，用当前这个对象来执行”

所以整句合起来就是：

“创建线程 `t`，让它去执行当前对象的 `Run()`”

---

## 第 9 步：只解释 `&Worker::Run`

你最容易把它误会成：

“直接调用 `Run()`”

这不对。

`&Worker::Run` **不是调用**。

它只是告诉程序：

“我要的是 `Worker` 类里的那个 `Run` 成员函数。”

你可以先把它理解成：

“指出要用哪个成员函数”

注意：

```cpp
&Worker::Run
```

还不能单独执行。

因为成员函数不是脱离对象单独存在的。

它必须依附某个对象。

---

## 第 10 步：只解释 `this`

`this` 是初学者最容易懵的点。

你先别把它想复杂。

在成员函数里面，`this` 你先当成一句中文：

“当前这个对象自己”

比如：

```cpp
void Start() {
    std::thread t(&Worker::Run, this);
    t.join();
}
```

如果是这个对象在调用：

```cpp
Worker w(7);
w.Start();
```

那么 `Start()` 里面的 `this`，指的就是：

“对象 `w` 自己”

更准确点说，它是“指向当前对象的指针”。

但你现在先记中文意思就够了：

```text
this = 当前这个对象自己
```

---

## 第 11 步：为什么成员函数不能像普通函数那样直接丢给 `std::thread`

先看普通函数：

```cpp
void Hello() {
    std::cout << "hello\n";
}
```

普通函数不属于任何对象。

所以你可以直接这样：

```cpp
std::thread t(Hello);
```

这没问题。

但是成员函数不一样。

比如：

```cpp
class Worker {
public:
    void Run() {
    }
};
```

这里的 `Run()` 不是一个游离在外面的普通函数。

它是：

“某个 `Worker` 对象的动作”

所以如果你只给：

```cpp
&Worker::Run
```

程序只知道：

“哦，要执行 `Run`”

但程序马上会追问你：

“哪个 `Worker` 对象的 `Run`？”

所以只给成员函数还不够。

你还必须同时给对象。

---

## 第 12 步：为什么 `&Worker::Run` 和 `this` 必须一起传

因为这两个各管一半。

`&Worker::Run` 负责回答：

“执行哪个成员函数？”

`this` 负责回答：

“让哪个对象来执行？”

两个拼起来才完整：

```cpp
std::thread(&Worker::Run, this)
```

你把它理解成下面这句就行：

```cpp
让 this 这个对象去调用 Run()
```

也就是近似：

```cpp
this->Run()
```

只是这次不是当前线程自己调，而是新线程去调。

---

## 第 13 步：新线程实际执行时，近似等价于什么

最适合新手记的版本是：

```cpp
std::thread(&Worker::Run, this)
```

近似等价于：

```cpp
this->Run();
```

区别只有一个：

- `this->Run();` 是当前线程里直接执行
- `std::thread(&Worker::Run, this)` 是新开一个线程去执行

如果你想再形象一点，可以把它脑补成：

```cpp
Worker* p = this;
std::thread t([p]() {
    p->Run();
});
```

这不是底层真实源码，只是帮助你理解：

线程拿到了对象，然后去调这个对象的成员函数。

---

## 第 14 步：为什么线程里能访问 `id_`

`Run()` 里有这句：

```cpp
std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
```

为什么线程里能访问 `id_`？

因为线程不是在执行一个乱七八糟的外部函数。

线程执行的是：

```cpp
this->Run()
```

既然是“这个对象自己在执行自己的成员函数”，那当然可以访问这个对象自己的成员变量：

```cpp
id_
```

所以你别把它理解成：

“线程自己带了一份 `id_`”

正确理解是：

“线程在替这个对象执行成员函数，所以访问的是这个对象里面的 `id_`”

---

## 第 15 步：`join()` 为什么必须写

这一句：

```cpp
t.join();
```

你先记成一句人话：

“主线程在这里等，等 `t` 这个线程执行完再继续”

为什么必须写？

因为如果你写了：

```cpp
std::thread t(&Worker::Run, this);
```

但后面不 `join()`，也不 `detach()`，那 `t` 这个局部变量离开作用域时，程序会直接终止。

也就是常说的：

```text
std::terminate
```

所以对初学者来说，最稳的做法就是：

```cpp
std::thread t(...);
t.join();
```

先别碰 `detach()`。

---

## 第 16 步：错误示例 1，为什么错

你现在自己手敲下面这个错误版本：

```cpp
#include <thread>

class Worker {
public:
    void Run() {
    }

    void Start() {
        std::thread t(&Worker::Run); // 错
        t.join();
    }
};
```

为什么错？

因为你只写了：

```cpp
&Worker::Run
```

这只告诉程序：

“我要成员函数 `Run`”

但是你没告诉程序：

“到底哪个对象来执行它”

所以不行。

错误理解：

“成员函数和普通函数一样，名字给过去就能跑。”

正确理解：

“成员函数必须绑定某个对象，所以只给 `&Worker::Run` 不够。”

---

## 第 17 步：错误示例 2，不 `join()` 会怎么样

再看这个错误版本：

```cpp
#include <thread>

class Worker {
public:
    void Run() {
    }

    void Start() {
        std::thread t(&Worker::Run, this);
        // 没有 join()
    }
};
```

为什么错？

因为函数结束后，局部变量 `t` 会被销毁。

但这个时候线程还没有被你善后。

C++ 规定：

如果线程对象销毁时还是“没 join、没 detach”的状态，程序直接结束。

你先别背术语。

你只要记住：

```text
线程对象用完之前，必须明确处理掉
```

对于初学者，处理方式就一个：

```cpp
t.join();
```

---

## 第 18 步：进阶版，给成员函数继续传参数

现在你再往原来的类里加一个函数：

```cpp
    void StartPrintDemo() {
        std::thread t(&Worker::PrintNTimes, this, 3, "hello");
        t.join();
    }
```

然后在 `private:` 里加：

```cpp
    void PrintNTimes(int n, const std::string& text) {
        for (int i = 0; i < n; ++i) {
            std::cout << "id_ = " << id_ << ", " << text
                      << " (" << i + 1 << "/" << n << ")\n";
        }
    }
```

最后把 `main()` 改成：

```cpp
int main() {
    Worker w(7);

    w.Start();
    w.StartPrintDemo();

    return 0;
}
```

这时完整代码就是：

```cpp
#include <iostream>
#include <string>
#include <thread>

class Worker {
public:
    explicit Worker(int id) : id_(id) {
    }

    void Start() {
        std::thread t(&Worker::Run, this);
        t.join();
    }

    void StartPrintDemo() {
        std::thread t(&Worker::PrintNTimes, this, 3, "hello");
        t.join();
    }

private:
    void Run() {
        std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
    }

    void PrintNTimes(int n, const std::string& text) {
        for (int i = 0; i < n; ++i) {
            std::cout << "id_ = " << id_ << ", " << text
                      << " (" << i + 1 << "/" << n << ")\n";
        }
    }

    int id_;
};

int main() {
    Worker w(7);

    w.Start();
    w.StartPrintDemo();

    return 0;
}
```

---

## 第 19 步：进阶版这一句到底怎么读

看这句：

```cpp
std::thread(&Worker::PrintNTimes, this, 3, "hello")
```

你要按顺序读：

1. 要执行的成员函数是 `&Worker::PrintNTimes`
2. 用当前对象 `this` 去执行
3. 额外参数继续往后传：`3`
4. 再继续传：`"hello"`

所以它近似等价于：

```cpp
this->PrintNTimes(3, "hello");
```

只是这次还是：

“新线程去执行”

---

## 第 20 步：错误理解 vs 正确理解

### 混淆点 1

错误理解：

“`&Worker::Run` 就是调用 `Run()`。”

正确理解：

“不是调用。它只是指出要用哪个成员函数。”

### 混淆点 2

错误理解：

“`this` 是线程对象。”

正确理解：

“不是。`this` 是当前 `Worker` 对象自己。”

### 混淆点 3

错误理解：

“线程里访问 `id_`，说明线程复制了一份 `id_`。”

正确理解：

“不是。线程是在执行这个对象的成员函数，所以访问的是这个对象里的 `id_`。”

### 混淆点 4

错误理解：

“`std::thread(&Worker::Run, this)` 和 `Run()` 完全一样。”

正确理解：

“执行的函数目标差不多，但运行线程不同。一个在当前线程，一个在新线程。”

### 混淆点 5

错误理解：

“只要线程能创建出来，`join()` 可写可不写。”

正确理解：

“不行。对这个最小例子来说，你必须 `join()`，不然程序会出问题。”

---

## 第 21 步：你现在应该自己改 3 次

不要只跑一次。

你至少自己改这 3 个地方：

### 练习 1

把：

```cpp
Worker w(7);
```

改成：

```cpp
Worker w(100);
```

看看输出为什么变成 `100`。

你要确认自己真的懂了：

调用的是哪个对象，访问的就是哪个对象的成员变量。

### 练习 2

把：

```cpp
std::thread t(&Worker::PrintNTimes, this, 3, "hello");
```

改成：

```cpp
std::thread t(&Worker::PrintNTimes, this, 5, "cpp");
```

看看为什么会打印 5 次 `cpp`。

你要确认自己懂了：

`this` 后面的东西，就是继续传给成员函数的参数。

### 练习 3

自己再加一个成员函数：

```cpp
void PrintOne(const std::string& text)
```

然后自己写：

```cpp
std::thread t(&Worker::PrintOne, this, "test");
```

你要确认自己已经能独立套这个写法了。

---

## 第 22 步：最后只背这 5 句

1. 普通函数可以直接给 `std::thread`，成员函数不行。
2. `&Worker::Run` 表示“要执行哪个成员函数”。
3. `this` 表示“当前哪个对象来执行这个成员函数”。
4. `std::thread(&Worker::Run, this)` 近似理解成“新线程执行 `this->Run()`”。
5. 用完线程对象前，初学者先老老实实 `join()`。

---

## 第 23 步：如果你想按最傻的方式记忆

你就把这句：

```cpp
std::thread(&Worker::Run, this)
```

死记成这句中文：

```text
开个新线程，让当前对象去跑自己的 Run()
```

先这么记，完全没问题。

等你以后再学深一点，再补“成员函数指针”“对象实例”这些词。

但第一遍入门，不需要先把自己绕晕。
