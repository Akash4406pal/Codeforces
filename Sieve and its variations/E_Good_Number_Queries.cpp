#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    cin>>q;
    vector<int>factor_count(1e6+1,1);
    for(int i=2;i<=1e6;i++){
        for(int j=i;j<=1e6;j+=i){
            factor_count[j]++;
        }
    }
    while (q--)
    {
        int x;
        cin>>x;
        if(factor_count[factor_count[x]]==2)cout<<"YES";
        else cout<<"NO";
        cout<<"\n";
    }
    return 0;
}