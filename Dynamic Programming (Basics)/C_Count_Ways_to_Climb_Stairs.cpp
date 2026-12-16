#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    const long long MOD=1e9+7;
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<long long>dp(n+1,0);
    dp[0]=1,dp[1]=1;
    for(int i=2;i<=n;i++)dp[i]=((dp[i-1]+dp[i-2])%MOD);
    cout<<dp[n];
    return 0;
}