#include<bits/stdc++.h>
#include<algorithm>
using namespace std;

#define mod 1000000007
int solverec(vector<int> v, int index, int k){ //brute force algo written by me, using a vector. Only rec, no dp.
    if(index == v.size()) return 1;
    int ans = 0;
    if(index >= 2 and (v[index-1] == v[index-2])){
        for(int i=0; i<k; i++){
            if(i != v[index-1]){
                v[index] = i;
                ans += (solverec(v, index+1, k) % mod);
            }
        }
    }
    else{
        for(int i=0; i<k; i++){
            v[index] = i;
            ans += (solverec(v, index+1, k) % mod);
        }
    }
    return (ans % mod);
}
int numberOfWays(int n, int k){
    vector<int> v(n);
    return solverec(v, 0, k);
}

#define mod 1000000007
int add(int a, int b){
    return ((a%mod) + (b%mod))%mod;
}
int mul(int a, int b){
    return ((a%mod) * 1LL * (b%mod))%mod;
}
int solverec(int n, int k){
    if(n == 1) return k;
    if(n == 2) return (k*k);
    int ans = ((k - 1)*((solverec(n - 1, k) % mod) + (solverec(n - 2, k) % mod)) % mod);
    return (ans % mod);
}
int solvemem(int n, int k, vector<int>& dp){
    if(n == 1) return k;
    if(n == 2) return (k*k);
    if(dp[n] != -1) return dp[n];
    dp[n] = mul(k-1, add(solvemem(n-1, k, dp), solvemem(n-2, k, dp))) % mod;
    return dp[n];
}
int numberOfWays(int n, int k){
    // return solverec(n, k);
    vector<int> dp(n+1, -1);
    return solvemem(n, k, dp);
} //similarly we can solve by tabulation and space optimization.

int main(){
    return 0;
}