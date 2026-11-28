#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<int>a(n);
    int leftEvenSum=0,rightEvenSum=0,leftOddSum=0,rightOddSum=0,count=0;
    for(int i=0;i<n;i++){
        cin>>a[i];
        if(i%2==0)rightEvenSum+=a[i];
        else rightOddSum+=a[i];
    }
    for(int i=0;i<n;i++){
        if(i%2==0){
            rightEvenSum-=a[i];
        }
        else rightOddSum-=a[i];
        int oddsum=rightEvenSum+leftOddSum,evenSum=leftEvenSum+rightOddSum;
        if(oddsum==evenSum)count++;
        if(i%2==0){
            leftEvenSum+=a[i];
        }
        else leftOddSum+=a[i];
    }
    cout<<count;
    return 0;
}