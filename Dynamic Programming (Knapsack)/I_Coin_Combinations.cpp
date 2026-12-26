#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int MOD= 1e9+7;
int f(int i,int curr,int x,vector<int>&a,vector<vector<int>>&dp){
    if(x==curr)return 1;
    if(i==a.size())return 0;
    if(dp[i][curr]!=-1)return dp[i][curr];
    int skip=f(i+1,curr,x,a,dp);
    int notSkip=0;
    if(curr+a[i]<=x)notSkip=f(i,curr+a[i],x,a,dp);
    return dp[i][curr]=(skip+notSkip)%(MOD);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,x;
    cin>>n>>x;
    vector<int>a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    vector<vector<int>>dp(n+1,vector<int>(x+1,-1));
    cout<<f(0,0,x,a,dp);
    return 0;
}