#include <functional>
#include <iostream>

struct RaftNode
{
    int id;

    void run()
    {
        std::cout << "node " << id << " running\n";
    }
};

int main()
{
    RaftNode node{42};
    void (RaftNode::*member)() = &RaftNode::run;

    (node.*member)();
    std::invoke(member, node);

    std::function<void(RaftNode&)> openCallback = member;
    openCallback(node);

    std::function<void()> closedCallback = [&node, member]
    {
        std::invoke(member, node);
    };
    closedCallback();

    return 0;
}
