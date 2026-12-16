#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
long long helper(int i,int n,vector<int>&a,vector<long long>&dp){
    if(i>=n)return 1e18;
    if(i==n-1)return 0;
    if(dp[i]!=-1)return dp[i];
    long long oneStep=helper(i+1,n,a,dp);
    long long twoStep=helper(i+2,n,a,dp);
    if(i+1<n)oneStep+=abs(a[i]-a[i+1]);
    if(i+2<n)twoStep+=abs(a[i]-a[i+2]);
    return dp[i]=min(oneStep,twoStep);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>heights(n);
    for(int i=0;i<n;i++)cin>>heights[i];
    vector<long long>dp(n+1,-1);
    cout<<helper(0,n,heights,dp);
    return 0;
}