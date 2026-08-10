#include <functional>
#include <iostream>
#include <type_traits>

struct RaftNode
{
    void run()
    {
        std::cout << "run\n";
    }
};

int main()
{
    using Member = void (RaftNode::*)();
    Member member = &RaftNode::run;

    static_assert(!std::is_invocable_v<Member>);
    static_assert(std::is_invocable_v<Member, RaftNode&>);
    static_assert(!std::is_constructible_v<std::function<void()>, Member>);
    static_assert(
        std::is_constructible_v<std::function<void(RaftNode&)>, Member>);

#ifdef SHOW_DIRECT_CALL_ERROR
    member();
#elif defined(SHOW_SIGNATURE_ERROR)
    std::function<void()> task = member;
#else
    std::cout << "Type constraints verified. Define an error macro to see diagnostics.\n";
    (void)member;
#endif

    return 0;
}
