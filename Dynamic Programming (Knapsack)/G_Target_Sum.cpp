#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int f(int i,int sum,int s,int offset,vector<int>&a,vector<vector<int>>&dp){
    if(i==a.size()){
        if(s==sum)return 1;
        else return 0;
    }
    if(dp[i][sum+offset]!=-1)return dp[i][sum+offset];
    int plus=f(i+1,sum-a[i],s,offset,a,dp);
    int minus=f(i+1,sum+a[i],s,offset,a,dp);
    return dp[i][sum+offset]=plus+minus;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,target;
    cin>>n>>target;
    vector<int>a(n);
    int totalSum=0;
    for(int i=0;i<n;i++){
        cin>>a[i];
        totalSum+=a[i];
    }
    
    vector<vector<int>>dp(n+1,vector<int>(2*totalSum+1,-1));
    cout<<f(0,0,target,totalSum,a,dp);
    return 0;
}