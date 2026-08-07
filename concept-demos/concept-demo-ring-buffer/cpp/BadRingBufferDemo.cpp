#include <cstddef>
#include <iostream>
#include <optional>
#include <vector>

// 错误点：允许使用全部槽位，却只靠 head_ == tail_ 判断空。
class BadRingBuffer {
public:
    explicit BadRingBuffer(std::size_t capacity) : slots_(capacity) {}

    void offer(int value) {
        slots_[tail_] = value;
        tail_ = (tail_ + 1) % slots_.size();
    }

    std::optional<int> poll() {
        if (empty()) {
            return std::nullopt;
        }
        const int value = slots_[head_];
        head_ = (head_ + 1) % slots_.size();
        return value;
    }

    bool empty() const { return head_ == tail_; }
    std::size_t head() const { return head_; }
    std::size_t tail() const { return tail_; }

private:
    std::vector<int> slots_;
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
};

int main() {
    BadRingBuffer buffer(3);
    buffer.offer(10);
    buffer.offer(20);
    buffer.offer(30);

    std::cout << "after filling: head=" << buffer.head() << ", tail=" << buffer.tail() << '\n';
    std::cout << std::boolalpha << "empty says: " << buffer.empty() << '\n';

    const auto result = buffer.poll();
    std::cout << "poll result: "
              << (result ? std::to_string(*result) : "empty, but 10/20/30 are still in the array")
              << '\n';
    return 0;
}
