#include<iostream>
#include<algorithm>
#include<vector>
#include<climits>
using namespace std;
long long helper(int i, int n, vector<long long>& dp, vector<int>& a) {
    if(i>n)return INT_MAX;
    if(i == n) return 0;
    if(dp[i] != -1) return dp[i];

    long long oneStep = helper(i+1, n, dp, a);
    long long twoStep = helper(i+2, n, dp, a);

    return dp[i] = a[i] + min(oneStep, twoStep);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>a(n+1);
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    if(n==1){
        cout<<a[1];
        return 0;
    }
   vector<long long>dp(n+1,-1);
   cout<<helper(0,n+1,dp,a);
}