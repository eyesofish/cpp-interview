#include <cstdint>
#include <cstdio>
#include <limits>

void printBits(const char* label, std::uint32_t value)
{
    std::printf("%-12s ", label);
    for (int bit = 31; bit >= 0; --bit)
    {
        std::printf("%u", (value >> bit) & 1U);
        if (bit % 4 == 0 && bit != 0)
        {
            std::printf(" ");
        }
    }
    std::printf("\n");
}

int main()
{
    const std::uint32_t five = 5;
    const std::uint32_t negativeFiveEncoding = ~five + 1U;

    printBits("5", five);
    printBits("~5 + 1", negativeFiveEncoding);

    std::uint32_t wrapped = std::numeric_limits<std::uint32_t>::max();
    ++wrapped;
    std::printf("uint32_t max + 1 = %u (defined)\n", wrapped);
    std::puts("Do not use unsigned wraparound to predict signed-overflow results.");
    return 0;
}
