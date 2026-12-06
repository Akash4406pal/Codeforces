#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
bool comp(int a,int b){
    int absA=abs(a),absB=abs(b);
    if(absA!=absB)return absA<absB;
    else return a<b;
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
    sort(a.begin(),a.end(),comp);
    for(int i=0;i<n;i++){
        cout<<a[i]<<" ";
    }
    return 0;
}