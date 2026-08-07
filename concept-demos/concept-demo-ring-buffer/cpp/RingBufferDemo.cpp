#include <cassert>
#include <cstddef>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity) : slots_(capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("capacity must be greater than zero");
        }
    }

    bool offer(T value) {
        if (full()) {
            return false;
        }

        slots_[tail_] = std::move(value);
        tail_ = (tail_ + 1) % capacity();
        ++size_;
        return true;
    }

    std::optional<T> poll() {
        if (empty()) {
            return std::nullopt;
        }

        std::optional<T> result = std::move(slots_[head_]);
        slots_[head_].reset();
        head_ = (head_ + 1) % capacity();
        --size_;
        return result;
    }

    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == capacity(); }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return slots_.size(); }

private:
    std::vector<std::optional<T>> slots_;
    std::size_t head_ = 0;  // 下一次读取的位置
    std::size_t tail_ = 0;  // 下一次写入的位置
    std::size_t size_ = 0;  // 消除 head_ == tail_ 的满空歧义
};

int main() {
    RingBuffer<int> buffer(3);

    std::cout << std::boolalpha;
    std::cout << "offer 10: " << buffer.offer(10) << '\n';
    std::cout << "offer 20: " << buffer.offer(20) << '\n';
    std::cout << "offer 30: " << buffer.offer(30) << '\n';

    const bool full_offer = buffer.offer(40);
    std::cout << "offer 40 when full: " << full_offer << '\n';
    assert(!full_offer);

    const auto first = buffer.poll();
    std::cout << "poll: " << first.value() << '\n';
    assert(first == 10);

    const bool wrapped_offer = buffer.offer(40);
    std::cout << "offer 40 after one poll: " << wrapped_offer << '\n';
    assert(wrapped_offer);

    const auto second = buffer.poll();
    const auto third = buffer.poll();
    const auto fourth = buffer.poll();
    std::cout << "poll sequence: "
              << second.value() << ' ' << third.value() << ' ' << fourth.value() << '\n';
    assert(second == 20 && third == 30 && fourth == 40);

    const auto empty_result = buffer.poll();
    std::cout << "poll when empty: " << (empty_result ? "value" : "empty") << '\n';
    assert(!empty_result);
    assert(buffer.empty() && buffer.size() == 0);

    std::cout << "all assertions passed\n";
    return 0;
}
