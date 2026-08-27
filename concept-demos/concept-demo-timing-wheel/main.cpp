#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <list>
#include <stdexcept>
#include <vector>

struct NaiveTimer
{
    int id;
    std::uint64_t deadline;
    bool fired = false;
};

class NaiveScheduler
{
public:
    void add(int id, std::uint64_t delay)
    {
        if (delay == 0)
        {
            throw std::invalid_argument("delay must be positive");
        }
        timers_.push_back({id, now_ + delay, false});
    }

    std::vector<int> tick()
    {
        ++now_;
        std::vector<int> fired;
        for (NaiveTimer& timer : timers_)
        {
            if (timer.fired)
            {
                continue;
            }

            ++inspections_;
            if (timer.deadline == now_)
            {
                timer.fired = true;
                fired.push_back(timer.id);
            }
        }
        return fired;
    }

    [[nodiscard]] std::uint64_t inspections() const noexcept
    {
        return inspections_;
    }

private:
    std::vector<NaiveTimer> timers_;
    std::uint64_t now_ = 0;
    std::uint64_t inspections_ = 0;
};

struct WheelTimer
{
    int id;
    std::uint64_t roundsLeft;
};

class TimingWheel
{
public:
    explicit TimingWheel(std::size_t slotCount)
        : slots_(slotCount)
    {
        if (slotCount == 0)
        {
            throw std::invalid_argument("slot count must be positive");
        }
    }

    void add(int id, std::uint64_t delay)
    {
        if (delay == 0)
        {
            throw std::invalid_argument("delay must be positive");
        }

        const std::uint64_t slotCount = slots_.size();
        const std::size_t slot = static_cast<std::size_t>(
            (currentSlot_ + delay % slotCount) % slotCount);
        const std::uint64_t rounds = (delay - 1) / slotCount;
        slots_[slot].push_back({id, rounds});
    }

    std::vector<int> tick()
    {
        currentSlot_ = (currentSlot_ + 1) % slots_.size();

        std::vector<int> fired;
        auto& bucket = slots_[currentSlot_];
        for (auto timer = bucket.begin(); timer != bucket.end();)
        {
            ++inspections_;
            if (timer->roundsLeft == 0)
            {
                fired.push_back(timer->id);
                timer = bucket.erase(timer);
            }
            else
            {
                --timer->roundsLeft;
                ++timer;
            }
        }
        return fired;
    }

    [[nodiscard]] std::uint64_t inspections() const noexcept
    {
        return inspections_;
    }

private:
    std::vector<std::list<WheelTimer>> slots_;
    std::size_t currentSlot_ = 0;
    std::uint64_t inspections_ = 0;
};

bool contains(const std::vector<int>& values, int target)
{
    return std::find(values.begin(), values.end(), target) != values.end();
}

int main()
{
    NaiveScheduler naive;
    TimingWheel wheel(4);

    for (const auto& [id, delay] :
         std::vector<std::pair<int, std::uint64_t>>{{1, 1}, {4, 4}, {5, 5}})
    {
        naive.add(id, delay);
        wheel.add(id, delay);
    }

    for (int tick = 1; tick <= 5; ++tick)
    {
        const std::vector<int> naiveFired = naive.tick();
        const std::vector<int> wheelFired = wheel.tick();
        assert(naiveFired == wheelFired);

        if (tick == 1)
        {
            assert(contains(wheelFired, 1));
        }
        if (tick == 4)
        {
            assert(contains(wheelFired, 4));
        }
        if (tick == 5)
        {
            assert(contains(wheelFired, 5));
        }
    }

    assert(wheel.inspections() < naive.inspections());
    std::cout << "naive inspections: " << naive.inspections() << '\n';
    std::cout << "wheel inspections: " << wheel.inspections() << '\n';
    std::cout << "all timing assertions passed\n";
    return 0;
}
