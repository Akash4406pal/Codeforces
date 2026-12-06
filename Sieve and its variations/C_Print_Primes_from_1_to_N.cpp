#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>count(n+1);
    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j+=i){
            count[j]++;
        }
    }
    int primeCount=0;
    for(int i=1;i<=n;i++){
        if(count[i]==2){
            cout<<i<<" ";
            primeCount++;
        }
    }
    cout<<"\n"<<primeCount;
    return 0;
}