#include<iostream>
#include<algorithm>
#include<vector>
#include<map>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,count=0;
    cin>>n;
    vector<int>a(n);
    map<int,int>freq;
    for(int i=0;i<n;i++){
        cin>>a[i];
        freq[a[i]]++;
    }
    for(auto x:freq){
        if(x.second>1){
            count++;
            cout<<x.first<<" ";
        }
    }
    if(count==0)cout<<-1;
    return 0;
}