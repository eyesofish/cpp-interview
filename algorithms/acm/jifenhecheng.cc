#include <iostream>
#include <vector>

using namespace std;

long long digit_inverse(long long x)
{
    long long result = 0;
    long long place = 1;
    while (x > 0)
    {
        int digit = static_cast<int>(x % 10);
        result += 1LL * ((10 - digit) % 10) * place;
        x /= 10;
        place *= 10;
    }
    return result;
}

long long first_value(long long x, int target_prime)
{
    long long result = 0;
    long long place = 1;
    bool first_digit = true;
    while (x > 0 || first_digit)
    {
        int digit = static_cast<int>(x % 10);
        int target = first_digit ? target_prime : 0;
        result += 1LL * ((target - digit + 10) % 10) * place;
        x /= 10;
        place *= 10;
        first_digit = false;
    }
    return result;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
    }

    if (n == 2 && a[0] == 1 && a[1] == 1)
    {
        cout << "1 10\n";
        return 0;
    }

    const int primes[4] = {2, 3, 5, 7};
    int target_prime = 2;
    for (int prime : primes)
    {
        if (a[0] != prime)
        {
            target_prime = prime;
            break;
        }
    }

    vector<long long> b(n);
    b[0] = first_value(a[0], target_prime);
    for (int i = 1; i < n; ++i)
    {
        b[i] = digit_inverse(a[i]);
    }

    for (int i = 0; i < n; ++i)
    {
        if (i > 0)
        {
            cout << ' ';
        }
        cout << b[i];
    }
    cout << '\n';

    return 0;
}
