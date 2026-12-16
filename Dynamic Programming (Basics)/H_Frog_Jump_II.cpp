#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
long long helper(int i,int n,int k,vector<int>&a,vector<long long>&dp){
    if(i>=n)return 1e18;
    if(i==n-1)return 0;
    if(dp[i]!=-1)return dp[i];
    long long ans=1e18;
    for(int j=1;i+j<n&&j<=k;j++){
        long long x=helper(i+j,n,k,a,dp);
        x+=abs(a[i]-a[i+j]);
        ans=min(ans,x);
    }
    return dp[i]=ans;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,k;
    cin>>n>>k;
    vector<int>heights(n);
    for(int i=0;i<n;i++)cin>>heights[i];
    vector<long long>dp(n+1,-1);
    cout<<helper(0,n,k,heights,dp);
    return 0;
}