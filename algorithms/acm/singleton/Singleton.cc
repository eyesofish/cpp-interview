#include <iostream>
using namespace std;
class Singleton
{
private:
    Singleton()
    {
    }

    ~Singleton() = default;

    Singleton(const Singleton &) = delete;
    Singleton &operator=(const Singleton &) = delete;

public:
    static Singleton &getInstance()
    {
        static Singleton instance;
        return instance;
    }
    void printAddress()
    {
        cout << this << endl;
    }
};
int main()
{
    Singleton &p1 = Singleton::getInstance();
    Singleton &p2 = Singleton ::getInstance();
    p1.printAddress();
    p2.printAddress();
}