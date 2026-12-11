#include <vector>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    const int N = 1000000;
    vector<int> spf(N + 1);

    for (int i = 1; i <= N; i++)
        spf[i] = i;

    for (int i = 2; 1LL * i * i <= N; i++) {
        if (spf[i] == i) {
            for (long long j = 1LL * i * i; j <= N; j += i) {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }

    while (q--) {
        int n;
        cin >> n;
        bool first = true;

        while (n != 1) {
            int prime = spf[n];
            int exponent = 0;

            while (n % prime == 0) {
                n /= prime;
                exponent++;
            }

            if (!first)
                cout << ' ';
            cout << prime << '^' << exponent;
            first = false;
        }

        cout << '\n';
    }
}