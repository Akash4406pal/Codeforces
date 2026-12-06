#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
bool comp(pair<string,int>a,pair<string,int>b){
    int markA=a.second,markB=b.second;
    if(markA!=markB)return markA>markB;
    else return a.first<b.first;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<pair<string,int>>s(n);
    for(int i=0;i<n;i++){
        cin>>s[i].first>>s[i].second;
    }
    sort(s.begin(),s.end(),comp);
    for(int i=0;i<n;i++){
        cout<<s[i].first<<" "<<s[i].second<<"\n";    
    }
    return 0;
}