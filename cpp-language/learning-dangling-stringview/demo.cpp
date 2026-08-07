#include <iostream>
#include <string>
#include <string_view>
#include <vector>

// 一个全局“黑洞”，防止编译器把 disturbMemory() 里的分配优化掉。
static volatile std::size_t g_sink = 0;

std::string makeString() {
    return "hello from temporary string";
}

// 尽量制造内存分配和覆盖压力，帮助更快暴露悬空指针/悬空 string_view。
// 注意：这不是“修复”问题，只是让 UB 更容易显现出来。
void disturbMemory() {
    std::vector<std::string> junk;
    junk.reserve(2048);

    for (int i = 0; i < 2048; ++i) {
        // 创建一些较大的字符串，促使堆分配、复用、覆盖。
        junk.emplace_back(1024, static_cast<char>('A' + (i % 26)));
    }

    for (const auto& s : junk) {
        g_sink += s.size();
    }
}

void badConstCharPtr() {
    std::cout << "[BAD const char*]\n";

    const char* p = makeString().c_str();
    // 这里 makeString() 返回的是一个临时 std::string。
    // 临时对象的生命周期只延续到“这一整条语句”结束，也就是这个分号处。
    // c_str() 借用的是该临时 string 内部 buffer 的地址。
    // 所以分号之后，p 已经指向无效内存，属于 dangling pointer。

    disturbMemory();

    // 这里继续使用 p 是未定义行为：可能输出乱码、旧值、看起来正常，
    // 也可能在 AddressSanitizer 下报错。
    std::cout << p << '\n';
    std::cout << '\n';
}

void badStringView() {
    std::cout << "[BAD string_view]\n";

    std::string_view sv = makeString();
    // string_view 不拥有数据，只保存“指针 + 长度”，借用的是 makeString()
    // 返回的那个临时 std::string 的字符内存。
    // 临时 string 在这条语句结束后析构，sv 立刻悬空。

    disturbMemory();

    // 这里继续使用 sv 是未定义行为：可能输出乱码、旧值、看起来正常，
    // 也可能在 AddressSanitizer 下报错。
    std::cout << sv << '\n';
    std::cout << '\n';
}

void goodOwner() {
    std::cout << "[GOOD owner]\n";

    std::string owner = makeString();
    // owner 是一个有名字的左值对象，生命周期持续到这个作用域结束。
    // 因此只要 owner 还活着，并且没有发生会让 buffer 失效的修改，
    // 下面的 c_str() 和 string_view 借用就是安全的。

    const char* p = owner.c_str();
    std::string_view sv = owner;

    disturbMemory();

    std::cout << p << '\n';
    std::cout << sv << '\n';
    std::cout << '\n';

    // 额外提醒：
    // 如果后续对 owner 做了可能触发重新分配的修改（例如 append、push_back 等），
    // 那么 p 和 sv 也可能失效。
}

int main() {
    std::cout << "Demonstrating dangling borrows from temporaries\n\n";

    badConstCharPtr();
    badStringView();
    goodOwner();

    std::cout << "If ASan reports an error, it may be stack-use-after-scope or heap-use-after-free.\n";
    std::cout << "If it does not always crash, that does NOT mean it is safe: this is still undefined behavior.\n";

    return 0;
}
