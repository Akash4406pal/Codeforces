#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,q;
    cin>>n>>q;
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i)
            isPrime[j] = false;
        }
    }
    vector<int>primeCount(n+1);
    int count=0;
    for(int i=0;i<=n;i++){
        if(isPrime[i])count++;
        primeCount[i]=count;
    }
    while(q--){
        int l,r;
        cin>>l>>r;
        cout<<primeCount[r]-primeCount[l-1]<<"\n";
    }
    return 0;
}