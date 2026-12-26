#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int f(int i,int sum,int currSum,vector<int>&a,vector<vector<int>>&dp){
    if(sum==currSum)return 0;
    if(i>=a.size())return 1e9;
    if(dp[i][currSum]!=-1)return dp[i][currSum];
    int skip=f(i+1,sum,currSum,a,dp);
    int notSkip=1e9;
    if(currSum+a[i]<=sum)notSkip=1+f(i,sum,currSum+a[i],a,dp);
    return dp[i][currSum]=min(skip,notSkip);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,sum;
    cin>>n>>sum;
    vector<int>coins(n);
    for(int i=0;i<n;i++)cin>>coins[i];
    vector<vector<int>>dp(n+1,vector<int>(sum+1,-1));
    int ans=f(0,sum,0,coins,dp);
    cout<<(ans==1e9?-1:ans);
    return 0;
}