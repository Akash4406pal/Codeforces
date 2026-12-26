#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
const int MOD=1e9+7;
int f(int i,int n,int s,vector<int>&a,vector<vector<int>>&dp){
    if(i>=n)return (s==0);
    if(dp[i][s]!=-1)return dp[i][s];
    int skip=f(i+1,n,s,a,dp);
    int notSkip=0;
    if(a[i]<=s)notSkip=f(i+1,n,s-a[i],a,dp);
    return dp[i][s]=(skip+notSkip)%MOD;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,s;
    cin>>n>>s;
    vector<int>a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    vector<vector<int>>dp(n+1,vector<int>(s+1,-1));
    cout<<f(0,n,s,a,dp);
    return 0;
}