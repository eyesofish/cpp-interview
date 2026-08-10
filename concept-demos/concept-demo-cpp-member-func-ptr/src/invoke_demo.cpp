#include <functional>
#include <iostream>
#include <thread>

struct RaftNode
{
    void run()
    {
        std::cout << "run on thread " << std::this_thread::get_id() << '\n';
    }
};

int main()
{
    RaftNode node;
    void (RaftNode::*member)() = &RaftNode::run;

    std::invoke(member, node);

    std::function<void(RaftNode&)> callback = member;
    callback(node);

    std::thread worker(member, &node);
    worker.join();
    return 0;
}
