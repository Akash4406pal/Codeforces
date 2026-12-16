#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
long long helper(int i,int n,vector<int>&a,vector<long long>&dp){
    if(i>=n)return 0;
    if(i==n-1)return a[i];
    if(dp[i]!=-1)return dp[i];
    long long skip=helper(i+1,n,a,dp);
    long long rob=a[i]+helper(i+2,n,a,dp);
    return dp[i]=max(skip,rob);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    if(n==1){cout<<a[0];return 0;}
    vector<long long>dp(n+1,-1);
    long long x=helper(0,n-1,a,dp);
    dp.assign(n+1,-1);
    long long y=helper(1,n,a,dp);
    cout<<max(x,y);
    return 0;
}