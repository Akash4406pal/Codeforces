#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
void printArrRev(vector<int>&a,int n){
    if(n<0)return;
    cout<<a[n]<<" ";
    printArrRev(a,n-1);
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
    printArrRev(a,n-1);
    return 0;
}