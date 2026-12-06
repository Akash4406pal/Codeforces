#include<iostream>
#include<unordered_map>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin>>s;
    unordered_map<char,int>freq;
    for(auto ch:s){freq[ch]++;}
    for(auto ch:s){
        if(freq[ch]==1){
            cout<<ch;
            return 0;}
    }
    cout<<-1;
    return 0;
}