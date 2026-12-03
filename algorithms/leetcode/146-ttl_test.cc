// LeetCode 146 带 TTL 变体的回归测试。
// 类的成员函数定义在 146-ttl.cc 里，所以这里直接包含它，单独编译本文件。
// 涉及计时的断言只依赖 sleep_for 至少睡够给定时长，并在 TTL 和等待时间之间留出余量。

#include "146-ttl.cc"

#include <cassert>
#include <chrono>
#include <thread>

namespace
{

void sleepMs(int ms)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

} // namespace

int main()
{
    // 容量满时淘汰最久未访问的键
    {
        LRUCache cache(2, 60000);
        cache.put(1, 1);
        cache.put(2, 2);
        assert(cache.get(1) == 1); // 访问 1 之后，2 成为最久未访问
        cache.put(3, 3);           // 超出容量，淘汰 2
        assert(cache.get(2) == -1);
        assert(cache.get(1) == 1);
        assert(cache.get(3) == 3);
    }

    // 更新已有键：改值，并刷新过期时间
    {
        LRUCache cache(2, 300);
        cache.put(1, 1);
        sleepMs(200);
        cache.put(1, 10); // 过期时间刷新为更新时刻 + 300 ms
        sleepMs(150);
        // 距首次写入至少 350 ms：不刷新就已过期；距更新约 150 ms，仍有效
        assert(cache.get(1) == 10);
    }

    // 过期后 get 返回 -1
    {
        LRUCache cache(2, 50);
        cache.put(1, 1);
        sleepMs(120);
        assert(cache.get(1) == -1);
    }

    // 容量为 0 时 put 不保存
    {
        LRUCache cache(0, 60000);
        cache.put(1, 1);
        assert(cache.get(1) == -1);
    }

    return 0;
}
