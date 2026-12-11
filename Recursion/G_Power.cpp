#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
long long power(int x,int n){
    if(n==0)return 1;
    long long smallPower=power(x,n/2);
    if(n%2==0)return smallPower*smallPower;
    else return smallPower*smallPower*x;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int x,n;
    cin>>x>>n;
    cout<<power(x,n);
    return 0;
}