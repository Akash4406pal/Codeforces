#include <iostream>
#include<vector>
using namespace std;
int main() {
    int n,ans=0;
    cin >> n;
    vector<int>spf(n + 1);
    for (int i = 1; i <= n; i++) spf[i] = i;
    for (int i = 2; i * i <= n; i++) {
    if (spf[i] == i) {                // i is prime
    for (int j = i * i; j <= n; j += i)
      if (spf[j] == j)              // not yet claimed
        spf[j] = i;
    }
    }
    for(int i=1;i<=n;i++){
        int x=i,count=0;
        while(x>1){
            int curr_prime=spf[x];
            while(x%curr_prime==0){
                x/=curr_prime;
            }
            count++;
        }
        if(count==2)ans++;
    }
    cout<<ans;
}