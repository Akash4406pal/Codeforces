#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int lastOcurence(vector<int>&a,int n,long long x){
    if(n<0)return -1;
    if(a[n]==x)return n+1;
    return lastOcurence(a,n-1,x);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++)cin>>a[i];
    long long x;
    cin>>x;
    cout<<lastOcurence(a,n-1,x);
    return 0;
}