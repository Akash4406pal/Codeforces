#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    cin>>q;
    vector<int>count(1e6+1);
    for(int i=1;i<=1e6;i++){
        for(int j=i;j<=1e6;j+=i){
            count[j]++;
        }
    }
    while(q--){
        int x;
        cin>>x;
        bool isPrime=count[x]==2;
        if(isPrime)cout<<"YES";
        else cout<<"NO";
        cout<<"\n";
    }
    return 0;
}