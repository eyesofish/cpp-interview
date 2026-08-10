#include <chrono>
#include <functional>
#include <iostream>
#include <thread>
#include <utility>

std::thread asyncFetchData(std::function<void(int)> callback)
{
    return std::thread(
        [callback = std::move(callback)]()
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
            callback(42);
        });
}

int main()
{
    std::thread worker = asyncFetchData(
        [](int value)
        {
            std::cout << "fetched value: " << value << '\n';
        });

    worker.join();
    return 0;
}
