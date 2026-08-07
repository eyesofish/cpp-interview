
#include <iostream>
using namespace std;
class ISocket
{
public:
    virtual void listen() = 0;
    virtual ~ISocket() = default;
};
class WinSocketAPI
{
public:
    void winListen()
    {
        cout << "Windows socket listen\n";
    }
};
class LinuxSocketAPI
{
public:
    void linuxListen()
    {
        cout << "Linux socket listen\n";
    }
};

class WinSocketAdapter : public ISocket
{
private:
    WinSocketAPI winApi;

public:
    void listen() override
    {
        winApi.winListen();
    }
};

class LinuxSocketAdapter : public ISocket
{
private:
    LinuxSocketAPI linuxApi;

public:
    void listen() override
    {
        linuxApi.linuxListen();
    }
};

int main()
{
    ISocket *s1 = new WinSocketAdapter();
    ISocket *s2 = new LinuxSocketAdapter();

    s1->listen();
    s2->listen();

    delete s1;
    delete s2;
    return 0;
}