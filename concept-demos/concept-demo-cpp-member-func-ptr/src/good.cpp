// ============================================================
// good.cpp — 三种正确绑定方式
// 编译：g++ -std=c++17 -pthread good.cpp -o good && ./good
// ============================================================

#include <functional>
#include <iostream>
#include <memory>

struct RaftNode {
    int id;

    RaftNode(int i) : id(i) {}

    void RunElectionLoop() {
        std::cout << "[id=" << id << "] RunElectionLoop called\n";
    }

    void HeartbeatTick() {
        std::cout << "[id=" << id << "] HeartbeatTick called\n";
    }
};

int main() {
    RaftNode node(42);

    // =============================================
    // 方式 1：.* 和 ->* 操作符 — 直接调用
    // =============================================
    {
        std::cout << "=== 方式 1: .* 和 ->* 直接调用 ===\n";

        // 声明成员函数指针（不绑对象）
        void (RaftNode::*mptr)() = &RaftNode::RunElectionLoop;

        // 通过对象调用：   对象 .* 成员函数指针
        (node.*mptr)();  // ✅ node 是栈对象

        // 通过指针调用：   指针 ->* 成员函数指针
        RaftNode* p = &node;
        (p->*mptr)();    // ✅ p 是指向 node 的指针

        std::cout << "                     ↑ 两次输出一样，都是 (id=42)\n\n";
    }

    // =============================================
    // 方式 2：lambda 绑定 — 变成 std::function
    // =============================================
    {
        std::cout << "=== 方式 2: lambda 绑定 this ===\n";

        // lambda 捕获 this，闭包内部完成 this->RunElectionLoop()
        std::function<void()> f1 = [&node]() { node.RunElectionLoop(); };
        f1();  // ✅ 直接调，不需要额外参数

        // 如果在成员函数内部，可以捕获 this：
        // std::function<void()> f = [this]() { RunElectionLoop(); };

        std::cout << "                     ↑ lambda 已经把 this 绑进去了\n\n";
    }

    // =============================================
    // 方式 3：std::bind 绑定 — 变成 std::function
    // =============================================
    {
        std::cout << "=== 方式 3: std::bind 绑定 this ===\n";

        // bind 的第一个参数是成员函数指针，第二个是对象
        std::function<void()> f2 = std::bind(&RaftNode::RunElectionLoop, &node);
        f2();  // ✅ 直接调

        // 也可以传指针：
        std::function<void()> f3 = std::bind(&RaftNode::RunElectionLoop, RaftNode(99));
        f3();  // ✅ bind 内部存了一份 RaftNode(99) 的拷贝

        std::cout << "                     ↑ bind 把 对象+方法 提前捆好了\n\n";
    }

    // =============================================
    // 补充：存储不同类型的成员函数
    // =============================================
    {
        std::cout << "=== 补充: 用 std::function 存不同的成员函数 ===\n";

        // 可以存 RunElectionLoop
        std::function<void()> cb = std::bind(&RaftNode::RunElectionLoop, &node);
        cb();  // → RunElectionLoop

        // 切换到 HeartbeatTick
        cb = std::bind(&RaftNode::HeartbeatTick, &node);
        cb();  // → HeartbeatTick

        std::cout << "                     ↑ 同一个 std::function 可以切换不同方法\n\n";
    }

    std::cout << "=== 一句话总结 ===\n";
    std::cout << "成员函数指针 = 只存代码入口，缺对象不能调\n";
    std::cout << "std::function = 对象+方法 打包好，随时直接调\n";
    std::cout << "转换方式: lambda 或 std::bind 把对象绑上去\n";

    return 0;
}
