#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int getMin(vector<int>&a,int n){
    if(n==0)return a[0];
    int prevMin=getMin(a,n-1);
    return min(a[n],prevMin);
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
    cout<<getMin(a,n-1);
    return 0;
}