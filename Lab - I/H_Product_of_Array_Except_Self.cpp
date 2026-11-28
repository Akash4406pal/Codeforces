#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,mul=1;
    cin>>n;
    vector<int>a(n),p(n),q(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
        p[i]=mul;
        mul*=a[i];
    }
    mul=1;
    for(int i=n-1;i>=0;i--){
        q[i]=mul;
        mul*=a[i];
    }
    for(int i=0;i<n;i++){
        cout<<p[i]*q[i]<< " ";
    }
    return 0;
}