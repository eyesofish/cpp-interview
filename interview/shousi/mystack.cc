class mystack
{
private:
    int size = 0;
    int *data;
    int capacity = 10;

public:
    mystack(int capacity)
    {
        if (capacity <= 0)
            throw std::invalid_argument("capacity must >0");

        this->capacity = capacity;
        data = new int[capacity];
    }
    mystack(const mystack &) = delete;
    mystack &operator=(const mystack &) = delete;

    bool pop()
    {
        if (size == 0)
            return false;
        else
        {
            size--;
            return true;
        }
    }
    void push(int a)
    {
        if (size == capacity)
        {
            capacity = capacity * 2;
            int *new_ptr = new int[capacity];
            for (int i = 0; i < size; i++)
            {
                new_ptr[i] = data[i];
            }
            delete[] data;
            data = new_ptr;
        }
        data[size] = a;
        size++;
    }
    bool isempty()
    {
        return size == 0;
    }
    int top()
    {
        if (size == 0)
            return -1;
        else
            return data[size - 1];
    }
    virtual ~mystack()
    {
        delete[] data;
    }
};
