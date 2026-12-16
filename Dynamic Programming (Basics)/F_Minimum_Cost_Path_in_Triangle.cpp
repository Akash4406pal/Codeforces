#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
#define int long long
int helper(int i,int j,int n,vector<vector<int>>&a,vector<vector<int>>&dp){
    if(i>=n||j>=a[i].size())return 1e18;
    if(i==n-1)return a[i][j];
    if(dp[i][j]!=-1)return dp[i][j];
    int down=helper(i+1,j,n,a,dp);
    int diagonal=helper(i+1,j+1,n,a,dp);
    return dp[i][j]=a[i][j]+min(down,diagonal);
}
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<vector<int>>triangle(n);
    for(int i=0;i<n;i++){
        for(int j=0;j<=i;j++){
            int x;
            cin>>x;
            triangle[i].push_back(x);
        }
    }
    vector<vector<int>>dp(n+1,vector<int>(n+1,-1));
    cout<<helper(0,0,n,triangle,dp);
    return 0;
}