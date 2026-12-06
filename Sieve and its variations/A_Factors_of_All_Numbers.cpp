#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<vector<int>>factors(n+1);
    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j+=i){
            factors[j].push_back(i);
        }
    }
    for(int i=1;i<=n;i++){
        for(int x:factors[i])cout<<x<<" ";
        cout<<"\n";
    }
    return 0;
}