// ============================================================
// bad.cpp — 错误写法合集
// 编译：g++ -std=c++17 -pthread bad.cpp -o bad
// 预期：两处编译错误（已注释掉，取消注释即可复现）
// ============================================================

#include <functional>
#include <thread>
#include <iostream>

struct RaftNode {
    int id = 42;

    void RunElectionLoop() {
        std::cout << "[id=" << id << "] RunElectionLoop called\n";
    }

    void HeartbeatTick() {
        std::cout << "[id=" << id << "] HeartbeatTick called\n";
    }

    // ---- 声明成员函数指针的正确姿势 ----
    void demo_declaration() {
        // 读法（从里往外）：
        //   1. *loop           → loop 是指针
        //   2. RaftNode::*loop  → 指向 RaftNode 的成员
        //   3. void (RaftNode::*loop)() → 指向"返回void、无参"的那个成员函数
        void (RaftNode::*loop)() = &RaftNode::RunElectionLoop;

        std::cout << "成员函数指针声明成功（但还没调用）\n";
    }

    // ---- 错误 1：成员函数指针不能直接 () 调用 ----
    void demo_bug1() {
        void (RaftNode::*ptr)() = &RaftNode::RunElectionLoop;

        // ---- 取消下面这行注释即可看到编译错误 ----
        // ptr();
        // error: must use '.*' or '->*' to call pointer-to-member function
        //         ↑ 编译器告诉你：没对象，不知道在谁身上调

        (void)ptr; // 仅用于演示，避免未使用警告
    }

    // ---- 错误 2：成员函数指针不能直接给 std::function ----
    void demo_bug2() {
        // ---- 取消下面这行注释即可看到编译错误 ----
        // std::function<void()> f = &RaftNode::RunElectionLoop;
        // error: no matching function for call to
        //        'std::function<void()>::function(void (RaftNode::*)())'
        //        ↑ std::function 不接受"缺对象的方法指针"
        //
        // 本质：std::function<void()> 要求一个能 f() 直接调的东西
        //       但成员函数指针不能单独调——必须先绑对象
        //       所以类型系统拒绝了这个转换
    }

    // ---- 对比：std::thread 可以直接接成员函数指针 ----
    void demo_thread_invoke() {
        // std::thread 遵循 INVOKE 协议，第一个参数是成员函数指针时，
        // 自动把第二个参数当 this
        std::thread t(&RaftNode::RunElectionLoop, this);
        t.join();
        // ✅ 能编译，能运行！

        // 因为 std::thread 内部等价于：
        //   (this->*&RaftNode::RunElectionLoop)();
        // 它识别出"第一个参数是成员函数指针"，自动合成调用
    }
};

int main() {
    RaftNode node;
    node.demo_declaration();
    node.demo_bug1();
    // node.demo_bug2();  // 取消注释看编译错误
    node.demo_thread_invoke();

    std::cout << "\n=== 总结 ===\n";
    std::cout << "成员函数指针 void (RaftNode::*)()\n";
    std::cout << "  = 只存 'RunElectionLoop 的代码入口偏移量'\n";
    std::cout << "  = 缺对象 → 不能调\n\n";

    std::cout << "std::function<void()>\n";
    std::cout << "  = 存 '一套完整的可调用物'\n";
    std::cout << "  = 对象 + 方法已经绑在一起 → 可以直接调\n\n";

    std::cout << "std::thread 为什么可以？\n";
    std::cout << "  → INVOKE 协议自动把第二个参数当 this\n";
    std::cout << "  → std::function 不走这个协议\n";

    return 0;
}
