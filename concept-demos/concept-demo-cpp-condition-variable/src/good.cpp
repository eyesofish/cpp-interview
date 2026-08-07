#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <vector>

std::mutex mtx;
std::condition_variable cv;
std::queue<int> queue;
bool done = false; // 生产者是否已完成

// ===== 消费者: 正确写法 =====
void consumer(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);

        // 正确: 两参数 wait，自动 while 循环检查条件
        // 等价于: while (queue.empty() && !done) { cv.wait(lock); }
        cv.wait(lock, []{ return !queue.empty() || done; });

        if (!queue.empty()) {
            int val = queue.front();
            queue.pop();
            std::cout << "[消费者" << id << "] 拿到: " << val << "\n";
            lock.unlock(); // 及时释放锁，让其他线程有机会拿锁
        } else if (done) {
            // queue 空了且生产者完成了 → 退出
            break;
        }
    }
}

// ===== 生产者: 正确写法 =====
void producer() {
    for (int i = 1; i <= 10; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 模拟生产耗时
        {
            std::lock_guard<std::mutex> lock(mtx);
            queue.push(i);
            std::cout << "[生产者] 生产: " << i << "\n";
        }
        // notify 放在锁外：减少 hurry-up-and-wait
        // 被唤醒的消费者不需要等生产者释放锁
        cv.notify_one();
    }
    {
        std::lock_guard<std::mutex> lock(mtx);
        done = true;
        std::cout << "[生产者] 生产完毕, 发出完成信号\n";
    }
    cv.notify_all(); // 用 notify_all 确保所有消费者都醒来检查 done
}

int main() {
    std::cout << "===== 正确版本: while + predicate =====\n";
    std::cout << "10 个任务, 2 个消费者, 数据不会丢, 不会崩\n\n";

    std::thread t1(consumer, 0);
    std::thread t2(consumer, 1);
    std::thread tp(producer);

    t1.join();
    t2.join();
    tp.join();

    std::cout << "\n[main] 所有线程安全退出, queue 剩余: " << queue.size() << "\n";
    return 0;
}
