// LeetCode 146 LRU 缓存的变体：每个键带过期时间（TTL）。
// put 写入或更新时把过期时间设为 now + ttl；get、put 碰到已过期的键，先删除再按不存在处理。
// 过期键是惰性删除的：没被访问的过期键仍占容量，直到按 LRU 顺序被淘汰。

#include <cstddef>
#include <unordered_map>
#include <chrono>
using namespace std;

using Clock = chrono::steady_clock;

struct Node
{
    int key, val;
    Clock::time_point expireAt;

    Node *pre = nullptr;
    Node *next = nullptr;

    Node(int k = 0, int v = 0) : key(k), val(v) {}
};

class LRUCache
{
    Node *dummy;
    int capacity;
    chrono::milliseconds ttl;
    unordered_map<int, Node *> mp;

    void push_front(Node *x)
    {
        x->next = dummy->next;
        x->pre = dummy;
        dummy->next->pre = x;
        dummy->next = x;
    }
    void remove(Node *x)
    {
        x->pre->next = x->next;
        x->next->pre = x->pre;
    }

    void eraseNode(Node *x)
    {
        remove(x);
        mp.erase(x->key);
        delete x;
    }
    bool expired(Node *x)
    {
        return Clock::now() >= x->expireAt;
    }
    Node *getNode(int key)
    {
        auto it = mp.find(key);
        if (it == mp.end())
            return nullptr;
        Node *x = it->second;
        if (expired(x))
        {
            eraseNode(x);
            return nullptr;
        }
        remove(x);
        push_front(x);
        return x;
    }

public:
    LRUCache(int capacity, int ttlMs) : capacity(capacity), ttl(ttlMs)
    {
        dummy = new Node();
        dummy->next = dummy;
        dummy->pre = dummy;
    }
    int get(int key)
    {
        Node *x = getNode(key);
        return x ? x->val : -1;
    }
    void put(int key, int value)
    {
        Node *x = getNode(key);
        if (x)
        {
            x->val = value;
            x->expireAt = Clock::now() + ttl;
            return;
        }

        if (capacity <= 0)
            return;
        x = new Node(key, value);
        x->expireAt = Clock::now() + ttl;

        mp[key] = x;
        push_front(x);
        if (mp.size() > static_cast<size_t>(capacity))
        {
            eraseNode(dummy->pre);
        }
    }
    ~LRUCache()
    {
        while (dummy->next != dummy)
        {
            eraseNode(dummy->next);
        }
        delete dummy;
    }
};
