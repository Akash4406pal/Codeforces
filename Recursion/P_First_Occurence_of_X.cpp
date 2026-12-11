#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int findOccurence(vector<int>&a,int n,int x){
    if(n==0){
        if(a[0]==x)return 1;
        else return -1;
    }
    int prev=findOccurence(a,n-1,x);
    if(prev==-1){
        if(a[n]==x)return n+1;
        else return -1;
    }
    else return prev;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,x;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    cin>>x;
    cout<<findOccurence(a,n-1,x);
    return 0;
}