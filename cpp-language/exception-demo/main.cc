#include <exception>
#include <string>
using namespace std;

class BizException : public exception
{
public:
    BizException(int code, const string &msg)
        : _code(code), _msg(msg) {}

    const char *what() const noexcept override
    {
        return _msg.c_str();
    }

    int code() const
    {
        return _code;
    }

private:
    int _code;
    string _msg;
};
