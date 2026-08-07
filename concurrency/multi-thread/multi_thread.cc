#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
void work(const string &name)
{
    for (int i = 1; i <= 3; i++)
    {
        cout << name << "step" << i << "\n";
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}
int main()
{
    thread t1(work, "thread-t1");
    thread t2(work, "thread-t2");
    t1.join();
    t2.join();
    return 0;
}
