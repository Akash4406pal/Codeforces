#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
long long helper(int i,int j,int n,int m,vector<vector<int>>&grid,vector<vector<long long>>&dp){
    if(i>=n || j>=m)return 1e18;
    if(i==n-1 && j==m-1)return grid[i][j];
    if(dp[i][j]!=-1)return dp[i][j];
    long long down=helper(i+1,j,n,m,grid,dp);
    long long right=helper(i,j+1,n,m,grid,dp);
    return dp[i][j]=grid[i][j]+min(down,right);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,m;
    cin>>n>>m;
    vector<vector<int>>grid(n,vector<int>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>grid[i][j];
        }
    }
    vector<vector<long long>>dp(n+1,vector<long long>(m+1,-1));
    cout<<helper(0,0,n,m,grid,dp);
    return 0;
}