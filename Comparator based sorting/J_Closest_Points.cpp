#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,a,b;
    cin>>n>>a>>b;
    vector<vector<int>>p(n,vector<int>(2));
    for(int i=0;i<n;i++){
        cin>> p[i][0]>>p[i][1];}
     sort(p.begin(), p.end(),
     [&](const vector<int>& p1, const vector<int>& p2) {
         long long d1 = 1LL * (p1[0] - a) * (p1[0] - a) +
                        1LL * (p1[1] - b) * (p1[1] - b);

         long long d2 = 1LL * (p2[0] - a) * (p2[0] - a) +
                        1LL * (p2[1] - b) * (p2[1] - b);

         if (d1 != d2) return d1 < d2;
         if (p1[0] != p2[0]) return p1[0] < p2[0];
         return p1[1] < p2[1];
     });
     for(int i=0;i<n;i++){
        cout<<p[i][0]<<" "<<p[i][1]<<"\n";
     }
    return 0;
}