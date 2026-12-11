 #include<iostream>
 #include<algorithm>
 #include<vector>
 using namespace std;
 #define int long long
 long long getSum(vector<int>&a,int n){
    if(n==0)return a[n];
    return a[n]+getSum(a,n-1);
 }
 signed main(){
     ios_base::sync_with_stdio(false);
     cin.tie(NULL);
     int n;
     cin>>n;
     vector<int>a(n);
     for(int i=0;i<n;i++){
        cin>>a[i];
     }
     cout<<getSum(a,n-1);
     return 0;
 }