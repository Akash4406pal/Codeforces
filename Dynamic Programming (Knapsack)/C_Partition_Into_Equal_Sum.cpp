#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
bool f(int i,int sum,int totalSum,vector<int>&a,vector<vector<int>>&dp){
    if(i==a.size())return 2*sum==totalSum;
    if(dp[i][sum]!=-1)return dp[i][sum];
    bool add=f(i+1,sum+a[i],totalSum,a,dp);
    bool skip=f(i+1,sum,totalSum,a,dp);
    return dp[i][sum]=add || skip;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,sum=0;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
        sum+=a[i];
    }
    vector<vector<int>>dp(n+1,vector<int>(sum+1,-1));
    bool ans=f(0,0,sum,a,dp);
    ans?cout<<"YES":cout<<"NO";
    return 0;
}