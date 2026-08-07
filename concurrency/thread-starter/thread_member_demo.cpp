#include <iostream>
#include <string>
#include <thread>

class Worker
{
public:
    explicit Worker(int id) : id_(id)
    {
    }
    void Start()
    {
        std::thread t(&Worker::Run, this);
        t.join();
    }

private:
    void Run()
    {
        std::cout << "Run() is executing in a new thread. id_ = " << id_ << '\n';
    }
    int id_;
};

int main()
{
    Worker w(7);
    w.Start();
    return 0;
}