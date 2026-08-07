#include <iostream>
#include <functional>
#include <thread>
#include <chrono>

void asyncFetchData(std::function<void(int)> callback)
{
    std::thread t([callback]())
    {
        std
    }
}