#include<bits/stdc++.h>
using namespace std;
int fibb(int n){
    if(n==0 or n==1){
        return n;
    }
    return fibb(n-1)+fibb(n-2);
}
int fib(int n){
    if(n==0 or n==1){
        return n;
    }
    vector<long long> v;
    v.push_back(0);
    v.push_back(1);
    for(int i=2; i<n; i++){
        v.push_back(v[i-1] + v[i-2]);
    }
    return v[n-1]+v[n-2];
} //a much much faster code
int powerr(int n, int m){
    int ans=1;
    for(int i=0; i<m; i++){
        ans=ans*n;
    }
    return ans;
}
void saydigits(int n){
    string array[10]={"zero","one","two","three","four","five","six","seven","eight","nine"};
    if(n/10 == 0){
        cout<<array[n]<<"\n";
        return;
    }
    int size=0, m=n, rem=0;
    while(m>0){
        m=m/10;
        size+=1;
    }
    // rem=n%10;
    rem=n/pow(10, size-1);
    cout<<array[rem]<<"\n";
    n=(n % powerr(10, size-1));
    return saydigits(n);
}

int main(){
    saydigits(10234567);
    cout<<"\n";
    return 0;
}
//ans of Q)https://www.codingninjas.com/codestudio/problems/count-ways-to-reach-nth-stairs_798650
// int countDistinctWays(int nStairs){
//     if(nStairs<0){
//         return 0;
//     }
//     if(nStairs==0){
//         return 1;
//     }
//     if(nStairs==1 or nStairs==2){
//         return nStairs;
//     }
//     vector<int> v;
//     v.push_back(1);
//     v.push_back(2);
//     for(int i=2; i<nStairs; i++){
//         v.push_back(v[i-1]+v[i-2]);
//     }
//     return v[nStairs-1];
//     // return countDistinctWays(nStairs-1)+countDistinctWays(nStairs-2);
// } //this code was giving TLE. it wont give tle when we will solve it by using DP.