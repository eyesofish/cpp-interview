#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

std::mutex mu;

int main() {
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

    std::thread b([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        std::cout << "B: 正在等待同一把锁...\n";

        // 这一行也会尝试加锁；如果 A 还在 {} 里面，B 会卡在这里等待
        std::unique_lock<std::mutex> lk(mu);

        std::cout << "B: 拿到锁，说明 A 离开 {} 后锁已经自动释放\n";
    });

    a.join();
    b.join();

    return 0;
}
