#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
std::queue<int> queue;
bool done = false; // 生产者是否已完成

// ===== 消费者: 错误写法 =====
void consumer(int id) {
    std::unique_lock<std::mutex> lock(mtx);

    // BUG 1: 用 if 而不是 while
    // 虚假唤醒后不会重新检查条件，直接读 queue → 可能读到空队列
    if (queue.empty()) {
        std::cout << "[消费者" << id << "] 队列空, 睡觉...\n";
        cv.wait(lock);  // ← 问题在这里
    }

    // BUG 2: 没有检查 queue 是否真的非空就访问
    // 到这里有三种情况 queue 可能还是空的:
    //   1. 虚假唤醒 (spurious wakeup) —— OS 无故唤醒
    //   2. 另一个消费者抢先消费了数据 (stolen condition)
    //   3. notify 发生在生产者放入数据之前 (lost wakeup)
    std::cout << "[消费者" << id << "] 醒来, queue.size() = "
              << queue.size() << "\n";

    if (!queue.empty()) {
        int val = queue.front();
        queue.pop();
        std::cout << "[消费者" << id << "] 拿到: " << val << "\n";
    } else {
        std::cout << "[消费者" << id << "] 哦不！queue 是空的！"
                  << "访问 front() 会崩溃！\n";
    }
}

// ===== 生产者: 正确写法 =====
void producer() {
    for (int i = 1; i <= 5; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // 模拟生产耗时
        {
            std::lock_guard<std::mutex> lock(mtx);
            queue.push(i);
            std::cout << "[生产者] 生产: " << i << ", notify_one\n";
        }
        cv.notify_one(); // notify 在锁外（两种写法都行，这里演示锁外通知）
    }
    {
        std::lock_guard<std::mutex> lock(mtx);
        done = true;
    }
    cv.notify_all();
}

int main() {
    std::cout << "===== 错误版本: if 代替 while =====\n";
    std::cout << "多跑几次，看看消费者有没有读到空 queue\n\n";

    std::thread t1(consumer, 0);
    std::thread t2(consumer, 1);
    std::thread tp(producer);

    t1.join();
    t2.join();
    tp.join();

    std::cout << "\n[main] 程序结束\n";
    return 0;
}
