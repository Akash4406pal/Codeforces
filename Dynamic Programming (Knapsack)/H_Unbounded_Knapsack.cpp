#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int f(int i,int sum,int W,vector<int>&w,vector<int>&v,vector<vector<int>>&dp){
    if(i==w.size())return -1;
    if(dp[i][sum]!=-1)return dp[i][sum];
    int skip=f(i+1,sum,W,w,v,dp);
    int notSkip=0;
    if(sum+w[i]<=W)notSkip=v[i]+f(i,sum+w[i],W,w,v,dp);
    return dp[i][sum]=max(skip,notSkip);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,W;
    cin>>n>>W;
    vector<int>v(n),w(n);
    for(int i=0;i<n;i++)cin>>v[i];
    for(int i=0;i<n;i++)cin>>w[i];
    vector<vector<int>>dp(n+1,vector<int>(W+1,-1));
    cout<<f(0,0,W,w,v,dp);
    return 0;
}