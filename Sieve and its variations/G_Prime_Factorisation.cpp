#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main() {
    long long n;
    cin >> n;

    vector<bool> prime(1000001, true);
    vector<int> primes;

    prime[0] = prime[1] = false;

    for (int i = 2; i <= 1000000; i++) {
        if (prime[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= 1000000; j += i)
                prime[j] = false;
        }
    }

    map<long long, int> ans;

    for (long long p : primes) {
        if (p * p > n) break;

        while (n % p == 0) {
            ans[p]++;
            n /= p;
        }
    }

    if (n > 1) ans[n]++;

    for (auto x : ans) {
        cout << x.first << "^" << x.second << ' ';
    }
}