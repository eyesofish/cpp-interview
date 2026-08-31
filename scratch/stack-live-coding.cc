#include <stdexcept>

class Stack
{
private:
    int* data;
    int topidx;
    int capacity;

    void resize()
    {
        const int newCapacity = capacity * 2;
        int* newData = new int[newCapacity];

        for (int i = 0; i <= topidx; ++i)
        {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    Stack() : data(new int[100]), topidx(-1), capacity(100)
    {
    }

    ~Stack()
    {
        delete[] data;
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(int value)
    {
        if (topidx == capacity - 1)
        {
            resize();
        }

        data[++topidx] = value;
    }

    void pop()
    {
        if (empty())
        {
            throw std::out_of_range("Stack is empty");
        }

        --topidx;
    }

    int top() const
    {
        if (empty())
        {
            throw std::out_of_range("Stack is empty");
        }

        return data[topidx];
    }

    bool empty() const
    {
        return topidx == -1;
    }

    int size() const
    {
        return topidx + 1;
    }
};
