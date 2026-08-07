// ============================================================
// invoke_demo.cpp — std::thread vs std::function 的 INVOKE 差异
// 编译：g++ -std=c++17 -pthread invoke_demo.cpp -o invoke_demo && ./invoke_demo
// ============================================================

#include <functional>
#include <thread>
#include <iostream>
#include <mutex>

std::mutex cout_mutex;
#define LOCKED_COUT(x) do { std::lock_guard<std::mutex> lk(cout_mutex); x; } while(0)

struct RaftNode {
    int id;

    RaftNode(int i) : id(i) {}

    void RunElectionLoop() {
        LOCKED_COUT(std::cout << "[RaftNode id=" << id
                               << "] RunElectionLoop 在线程 "
                               << std::this_thread::get_id() << "\n");
    }

    void HeartbeatTick() {
        LOCKED_COUT(std::cout << "[RaftNode id=" << id
                               << "] HeartbeatTick 在线程 "
                               << std::this_thread::get_id() << "\n");
    }
};

// 一个不走 INVOKE 协议的普通函数（演示 std::function 的行为）
void normal_function() {
    LOCKED_COUT(std::cout << "normal_function 被调用\n");
}

int main() {
    RaftNode node(99);

    std::cout << "主线程 id: " << std::this_thread::get_id() << "\n\n";

    // =========================================
    // 1. std::thread：遵循 INVOKE 协议
    // =========================================
    {
        std::cout << "=== 1. std::thread 直接接成员函数指针 ===\n";

        // ✅ 能编译！std::thread 的构造函数遵循 INVOKE 协议
        // 内部自动做：(arg1->*func)(args...)
        // 即：(&node->*&RaftNode::RunElectionLoop)()
        std::thread t(&RaftNode::RunElectionLoop, &node);
        t.join();

        std::cout << "   ↑ std::thread 自动把 &node 当 this 绑定\n";
        std::cout << "   INVOKE 协议：第一个参数是成员函数指针时，\n";
        std::cout << "   第二个参数自动成为调用对象\n\n";
    }

    // =========================================
    // 2. std::function：不遵循 INVOKE 协议
    // =========================================
    {
        std::cout << "=== 2. std::function 不接受成员函数指针 ===\n";

        // ❌ 下面这行不能编译（取消注释试试）：
        // std::function<void()> f = &RaftNode::RunElectionLoop;

        // ✅ 必须先绑定对象：
        std::function<void()> f = std::bind(&RaftNode::RunElectionLoop, &node);
        f();  // 在主线程调用

        std::cout << "   ↑ std::function 必须手动绑定对象\n";
        std::cout << "   它只认 '一个能 f() 调用的东西'\n\n";
    }

    // =========================================
    // 3. 用 std::function 打包后给 std::thread
    // =========================================
    {
        std::cout << "=== 3. std::function 打包后给 std::thread ===\n";

        // 先把成员函数绑好对象，变成 std::function
        std::function<void()> task = std::bind(&RaftNode::HeartbeatTick, &node);

        // 再把 std::function 交给 std::thread
        // 这时 std::function<void()> 本身就是一个"能 () 调用的东西"
        std::thread t(task);
        t.join();

        std::cout << "   ↑ 先 bind 成 function，再给 thread\n";
        std::cout << "   这时 INVOKE 识别的是 function 本身（不是成员函数指针）\n\n";
    }

    // =========================================
    // 4. std::invoke：C++17 的统一调用
    // =========================================
    {
        std::cout << "=== 4. C++17 std::invoke 统一调用 ===\n";

        // std::invoke 也遵循 INVOKE 协议
        std::invoke(&RaftNode::RunElectionLoop, &node);
        //         ^^^^^^^^^^^^^^^^^^^^^^^^^^^  ^^^^
        //         成员函数指针                  this
        //
        // invoke 内部识别出"第一个参数是成员函数指针"，
        // 自动用第二个参数当 this 合成调用

        std::cout << "   ↑ std::invoke 也遵循 INVOKE 协议\n\n";
    }

    // =========================================
    // 总结表格
    // =========================================
    std::cout << "=== 总结：谁遵循 INVOKE 协议？ ===\n";
    std::cout << "  std::invoke()   → ✅ 支持成员函数指针\n";
    std::cout << "  std::thread()   → ✅ 支持成员函数指针\n";
    std::cout << "  std::async()    → ✅ 支持成员函数指针\n";
    std::cout << "  std::function   → ❌ 不支持（必须先 bind/lambda）\n";
    std::cout << "  std::bind()     → ✅ 专门做绑定的，支持\n";

    return 0;
}
