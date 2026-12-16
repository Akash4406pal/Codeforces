#include<iostream>
#include<algorithm>
#include<vector>
#include<climits>
using namespace std;
long long f(int i,int weight,vector<int>&w,vector<int>&v,vector<vector<long long>>&dp){
    if(i>=w.size())return 0;
    if(dp[i][weight]!=-1)return dp[i][weight];
    long long notSkip=INT_MIN;
    long long skip=f(i+1,weight,w,v,dp);
    if(w[i]<=weight)notSkip=v[i]+f(i+1,weight-w[i],w,v,dp);
    return dp[i][weight]=max(skip,notSkip);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,w;
    cin>>n>>w;
    vector<int>weights(n),values(n);
    for(int i=0;i<n;i++)cin>>weights[i];
    for(int i=0;i<n;i++)cin>>values[i];
    vector<vector<long long>>dp(n+1,vector<long long>(w+1,-1));
    cout<<f(0,w,weights,values,dp);
    return 0;
}