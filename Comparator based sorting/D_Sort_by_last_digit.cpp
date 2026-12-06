#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
bool comp(int a,int b){
    int lst_dgt_a=abs(a)%10,lst_dgt_b=abs(b)%10;
    if(lst_dgt_a!=lst_dgt_b)return lst_dgt_a<lst_dgt_b;
    else return a<b;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    sort(a.begin(),a.end(),comp);
    for(int i=0;i<n;i++){
        cout<<a[i]<<" ";
    }
    return 0;
}