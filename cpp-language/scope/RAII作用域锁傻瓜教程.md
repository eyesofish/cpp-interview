# C++ 裸代码块作用域 + RAII 自动释放锁 + unique_lock 生命周期

这个 demo 的目标很简单：亲手观察下面这种写法为什么离开 `{}` 后锁会自动释放。

```cpp
{
    std::unique_lock<std::mutex> lk(mu);
    // 临界区
}
```

你要在这个目录下操作：

```powershell
cd D:\Github\cpp-interview\作用域
```

建议先把 `demo.cpp` 清空，然后跟着下面一步一步敲。

## 第 1 步：写头文件

先在 `demo.cpp` 里敲：

```cpp
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
```

这几个头文件分别负责：

- `<chrono>`：时间，比如 sleep 2 秒
- `<iostream>`：打印输出
- `<mutex>`：互斥锁
- `<thread>`：创建线程

## 第 2 步：定义一把全局锁

继续敲：

```cpp
std::mutex mu;
```

这就是线程 A 和线程 B 要抢的同一把锁。

## 第 3 步：写 main 函数外壳

继续敲：

```cpp
int main() {
```

注意：这里先不要急着写最后的 `}`，后面的线程 A、线程 B 都写在 `main` 里面。

## 第 4 步：写线程 A

继续敲：

```cpp
    std::thread a([] {
        std::cout << "A: 准备进入普通代码块 {}\n";

        {
            // 这一行加锁：unique_lock 构造时会调用 mu.lock()
            std::unique_lock<std::mutex> lk(mu);

            // RAII：把“锁的占有”绑定到局部变量 lk 的生命周期上
            std::cout << "A: 已经拿到锁，在 {} 里面睡 2 秒\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));

        } // 这一行因为离开作用域自动解锁：lk 析构时调用 mu.unlock()

        std::cout << "A: 已经离开 {}，没有手动 unlock()\n";
    });
```

重点看这一小段：

```cpp
        {
            std::unique_lock<std::mutex> lk(mu);
        }
```

这对 `{}` 只是普通作用域，不是新线程。

`lk` 是 `{}` 里面的局部变量。

`lk` 创建时会加锁，离开 `{}` 时会自动析构，析构时会自动解锁。

## 第 5 步：写线程 B

继续敲：

```cpp
    std::thread b([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        std::cout << "B: 正在等待同一把锁...\n";

        // 这一行也会尝试加锁；如果 A 还在 {} 里面，B 会卡在这里等待
        std::unique_lock<std::mutex> lk(mu);

        std::cout << "B: 拿到锁，说明 A 离开 {} 后锁已经自动释放\n";
    });
```

这里让 B 晚 300 毫秒启动。

这样 A 会先拿到锁，然后睡 2 秒。

B 打印“正在等待同一把锁”之后，会卡在这一行：

```cpp
        std::unique_lock<std::mutex> lk(mu);
```

因为这时候锁还在 A 手里。

## 第 6 步：等待两个线程结束

继续敲：

```cpp
    a.join();
    b.join();

    return 0;
}
```

`join()` 的意思是：主线程等 A 和 B 都执行完再退出。

## 第 7 步：编译

在 PowerShell 里执行：

```powershell
g++ -std=c++17 demo.cpp -pthread -o demo
```

如果没有报错，说明编译成功。

## 第 8 步：运行

Windows PowerShell 里执行：

```powershell
.\demo.exe
```

Linux/macOS 或 Git Bash 里通常是：

```bash
./demo
```

## 你应该观察到的输出顺序

输出大概是这样：

```text
A: 准备进入普通代码块 {}
A: 已经拿到锁，在 {} 里面睡 2 秒
B: 正在等待同一把锁...
A: 已经离开 {}，没有手动 unlock()
B: 拿到锁，说明 A 离开 {} 后锁已经自动释放
```

重点观察这两行的顺序：

```text
A: 已经离开 {}，没有手动 unlock()
B: 拿到锁，说明 A 离开 {} 后锁已经自动释放
```

B 一定是在 A 离开 `{}` 之后才拿到锁。

这说明 A 没有手动写 `unlock()`，但锁确实被释放了。

原因就是：`lk` 离开 `{}` 后自动析构，`std::unique_lock` 的析构函数会自动解锁。

## 最后 5 句话

`{}` 不是新线程，只是普通作用域。

`lk` 是局部变量。

`unique_lock` 构造时加锁。

`unique_lock` 析构时解锁。

所以可以用 `{}` 精准控制锁的持有时间。
