#include <algorithm>
#include <memory>
#include <optional>
#include <stdexcept>

class mystack
{
public:
    explicit mystack(int capacity)
        : capacity_(capacity),
          data_(capacity > 0 ? std::make_unique<int[]>(capacity) : nullptr)
    {
        if (capacity <= 0)
        {
            throw std::invalid_argument("capacity must be positive");
        }
    }

    mystack(const mystack&) = delete;
    mystack& operator=(const mystack&) = delete;
    mystack(mystack&&) noexcept = default;
    mystack& operator=(mystack&&) noexcept = default;

    bool pop() noexcept
    {
        if (size_ == 0)
        {
            return false;
        }

        --size_;
        return true;
    }

    void push(int value)
    {
        if (size_ == capacity_)
        {
            grow();
        }

        data_[size_++] = value;
    }

    [[nodiscard]] bool empty() const noexcept
    {
        return size_ == 0;
    }

    [[nodiscard]] std::optional<int> top() const noexcept
    {
        if (empty())
        {
            return std::nullopt;
        }
        return data_[size_ - 1];
    }

private:
    void grow()
    {
        const int newCapacity = capacity_ * 2;
        auto newData = std::make_unique<int[]>(newCapacity);
        std::copy_n(data_.get(), size_, newData.get());
        data_ = std::move(newData);
        capacity_ = newCapacity;
    }

    int size_ = 0;
    int capacity_;
    std::unique_ptr<int[]> data_;
};
