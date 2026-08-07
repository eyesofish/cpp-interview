// 时间轮算法 — 最小可跑 Demo
// 对比：朴素 O(n) 扫描 vs 时间轮 O(1) 滴答
// 编译：g++ -std=c++17 -O2 main.cpp -o main.exe
// 运行：./main.exe
//
// 这个 demo 用 60 个槽位模拟一个"秒轮"，再叠加一个"分轮"做级联。
// 每个滴答（tick）代表 1 秒，总共跑 120 个滴答。

#include <iostream>
#include <vector>
#include <list>
#include <functional>
#include <string>
#include <cstdint>
#include <chrono>
#include <unordered_map>

// ────────────────────────────────────────
// 1. 朴素版本：所有定时器放一个大数组，每 tick 全量扫描
// ────────────────────────────────────────
struct NaiveTimer {
    int       id;
    int64_t   deadline;  // 到期时间（绝对 tick）
    std::string name;
};

struct NaiveScheduler {
    std::vector<NaiveTimer> timers;
    int64_t now = 0;
    int scanCount = 0;
    bool verbose = true;

    void add(int id, int64_t delay, std::string name) {
        timers.push_back({id, now + delay, name});
    }

    void setVerbose(bool v) { verbose = v; }

    void tick() {
        now++;
        for (auto& t : timers) {
            scanCount++;
            if (t.deadline == now) {
                if (verbose) {
                    std::cout << "  [朴素] 滴答 " << now
                              << " → 触发! id=" << t.id
                              << " (" << t.name << ")" << std::endl;
                }
            }
        }
    }
};

// ────────────────────────────────────────
// 2. 时间轮版本：哈希到槽位，每 tick 只处理当前槽
// ────────────────────────────────────────
struct WheelTimer {
    int       id;
    int64_t   roundsLeft;  // 还剩多少圈才到期
    std::string name;
};

class TimingWheel {
    int  numSlots;                        // 槽位数（秒轮 60 个）
    int  currentSlot = 0;                 // 指针当前指向的槽
    std::vector<std::list<WheelTimer>> slots;  // 每个槽挂一串定时器
    int64_t tickCount = 0;
    bool verbose = true;                  // 是否打印每次触发
public:
    int scanCount = 0;   // 统计槽位处理次数

    // 上层分轮（分轮），当秒轮转一圈时从分轮取定时器
    TimingWheel* overflowWheel = nullptr;

    TimingWheel(int slots_) : numSlots(slots_), slots(slots_) {}

    void setVerbose(bool v) { verbose = v; }

    // 添加定时器：delay 是相对滴答数
    void add(int id, int64_t delay, std::string name) {
        if (delay <= 0) return;

        // delay 太大，交给上层轮
        if (overflowWheel && delay >= numSlots) {
            overflowWheel->add(id, delay, name);
            return;
        }

        int slot = (currentSlot + delay) % numSlots;
        int64_t rounds = delay / numSlots;
        slots[slot].push_back({id, rounds, name});
    }

    // 滴答一次：先推进指针，再处理新槽位
    std::vector<int> tick() {
        tickCount++;

        // 先推进指针（当前槽表示"本次要处理的槽"）
        currentSlot = (currentSlot + 1) % numSlots;

        // 如果上层轮存在且本层转了一圈，触发上层级联
        if (overflowWheel && currentSlot == 0) {
            overflowWheel->tick();
        }

        std::vector<int> fired;
        auto& slot = slots[currentSlot];
        auto it = slot.begin();
        while (it != slot.end()) {
            scanCount++;
            if (it->roundsLeft <= 0) {
                if (verbose) {
                    std::cout << "  [时间轮] 滴答 " << tickCount
                              << " → 触发! id=" << it->id
                              << " (" << it->name << ")" << std::endl;
                }
                fired.push_back(it->id);
                it = slot.erase(it);
            } else {
                it->roundsLeft--;
                ++it;
            }
        }

        return fired;
    }
};

// ────────────────────────────────────────
// 3. 对比实验
// ────────────────────────────────────────
int main() {
    std::cout << "=================================================\n";
    std::cout << "  时间轮算法 — 对比实验\n";
    std::cout << "=================================================\n\n";

    // ─── 朴素版本实验 ───
    std::cout << "【实验 1】朴素 O(n) 扫描\n";
    std::cout << "  添加 3 个定时器：1s, 3s, 5s 后触发\n\n";

    NaiveScheduler naive;
    naive.add(1, 1, "一秒任务");
    naive.add(2, 3, "三秒任务");
    naive.add(3, 5, "五秒任务");

    for (int i = 0; i < 6; i++) {
        naive.tick();
    }
    std::cout << "  总扫描次数: " << naive.scanCount
              << " (3个定时器 × 6次滴答 = 最坏情况每 tick 扫描全部)\n\n";

    // ─── 时间轮版本实验 ───
    std::cout << "【实验 2】时间轮 O(1) 滴答\n";
    std::cout << "  使用 60 槽位秒轮，同样添加 3 个定时器\n\n";

    TimingWheel wheel(60);
    wheel.add(1, 1, "一秒任务");
    wheel.add(2, 3, "三秒任务");
    wheel.add(3, 5, "五秒任务");

    for (int i = 0; i < 6; i++) {
        wheel.tick();
    }
    std::cout << "  总槽位处理次数: " << wheel.scanCount
              << " (只在到期时才处理，不扫描无关槽)\n\n";

    // ─── 规模对比 ───
    std::cout << "【实验 3】规模对比：10000 个定时器，跑 120 tick\n\n";

    // 朴素版（关闭输出，避免刷屏）
    NaiveScheduler bigNaive;
    bigNaive.setVerbose(false);
    for (int i = 0; i < 10000; i++) {
        bigNaive.add(i, (i % 120) + 1, "t");
    }
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < 120; i++) bigNaive.tick();
    auto t2 = std::chrono::steady_clock::now();
    auto nsNaive = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "  朴素版: 扫描 " << bigNaive.scanCount << " 次, "
              << "耗时 " << nsNaive << " μs\n";

    // 时间轮版（关闭输出，避免刷屏）
    TimingWheel bigWheel(60);
    bigWheel.setVerbose(false);
    for (int i = 0; i < 10000; i++) {
        bigWheel.add(i, (i % 120) + 1, "t");
    }
    auto t3 = std::chrono::steady_clock::now();
    for (int i = 0; i < 120; i++) bigWheel.tick();
    auto t4 = std::chrono::steady_clock::now();
    auto nsWheel = std::chrono::duration_cast<std::chrono::microseconds>(t4 - t3).count();

    std::cout << "  时间轮版: 处理 " << bigWheel.scanCount << " 次, "
              << "耗时 " << nsWheel << " μs\n";

    std::cout << "\n=================================================\n";
    std::cout << "  结论：定时器越多，时间轮优势越明显\n";
    std::cout << "  朴素版: O(定时器总数 × tick 数)\n";
    std::cout << "  时间轮: O(到期的定时器数 × tick 数 + 空槽开销)\n";
    std::cout << "=================================================\n";

    return 0;
}
