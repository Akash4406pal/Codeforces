#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
bool comp(string a,string b){
    int sizeA=a.size(),sizeB=b.size();
    if(sizeA!=sizeB)return a.size()<b.size();
    else{
        return a<b;
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<string>s(n);
    for(int i=0;i<n;i++){
        cin>>s[i];
    }
    sort(s.begin(),s.end(),comp);
    for(int i=0;i<n;i++){
        cout<<s[i]<<"\n"; 
    }
    return 0;
}