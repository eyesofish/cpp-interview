#include <iostream>
#include <vector>

using namespace std;

vector<int> build_primes(int limit)
{
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = false;
    is_prime[1] = false;

    for (int i = 2; 1LL * i * i <= limit; ++i)
    {
        if (!is_prime[i])
        {
            continue;
        }
        for (int j = i * i; j <= limit; j += i)
        {
            is_prime[j] = false;
        }
    }

    vector<int> primes;
    for (int i = 2; i <= limit; ++i)
    {
        if (is_prime[i])
        {
            primes.push_back(i);
        }
    }
    return primes;
}

bool is_good_number(int n, const vector<int> &primes)
{
    while (n % 2 == 0)
    {
        n /= 2;
    }

    int odd_prime_count = 0;
    for (int prime : primes)
    {
        if (prime == 2)
        {
            continue;
        }
        if (1LL * prime * prime > n)
        {
            break;
        }
        if (n % prime != 0)
        {
            continue;
        }

        ++odd_prime_count;
        while (n % prime == 0)
        {
            n /= prime;
        }
    }

    if (n > 1)
    {
        ++odd_prime_count;
    }

    return (odd_prime_count % 2) == 1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const vector<int> primes = build_primes(31623);

    int t = 0;
    cin >> t;
    while (t--)
    {
        int n = 0;
        cin >> n;
        cout << (is_good_number(n, primes) ? "YES" : "NO") << '\n';
    }

    return 0;
}
