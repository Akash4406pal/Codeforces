#include <iostream>
#include <unordered_set>
using namespace std;

#define int long long

signed main() {
    int n;
    cin >> n;
    unordered_set<int> st;
    for (int p = 2; p * p <= n; p++) {
        while (n % p == 0) {
            st.insert(p);
            n /= p;
        }
    }
    if (n > 1)
        st.insert(n);
    cout << st.size();
}