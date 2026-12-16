#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int f(int i,int n,int s,vector<int>&a,vector<vector<int>>&dp){
    if(s==0)return true;
    if(i>=n)return false;
    if(dp[i][s]!=-1)return dp[i][s];
    bool skip=f(i+1,n,s,a,dp);
    bool notSkip=false;
    if(s-a[i]>=0)notSkip=f(i+1,n,s-a[i],a,dp);
    return dp[i][s]=skip||notSkip;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,s;
    cin>>n>>s;
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    vector<vector<int>>dp(n+1,vector<int>(s+1,-1));
    int ans=f(0,n,s,a,dp);
    ans==1?cout<<"YES":cout<<"NO";
    return 0;
}