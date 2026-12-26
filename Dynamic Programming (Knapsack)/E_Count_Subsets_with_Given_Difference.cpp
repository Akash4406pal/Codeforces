#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int f(int i,int sum,int totalSum,int k,vector<int>&a,vector<vector<int>>&dp){
    if(i==a.size()){
     if(sum-(totalSum-sum)==k)return 1;
     else return 0;
    }
    if(dp[i][sum]!=-1)return dp[i][sum];
    int add=f(i+1,sum+a[i],totalSum,k,a,dp);
    int skip=f(i+1,sum,totalSum,k,a,dp);
    return dp[i][sum]=add+skip;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,k,sum=0;
    cin>>n>>k;
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
        sum+=a[i];
    }
    vector<vector<int>>dp(n+1,vector<int>(sum+1,-1));
    cout<<f(0,0,sum,k,a,dp);
    return 0;
}