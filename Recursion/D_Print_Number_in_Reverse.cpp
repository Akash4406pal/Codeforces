#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
void printReverse(long long n){
    if(n==0)return;
    cout<<n%10;
    printReverse(n/10);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long n;
    cin>>n;
    if(n==0){
        cout<<0;
    }
    else{printReverse(n);}
    return 0;
}