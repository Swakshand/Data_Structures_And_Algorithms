#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
#define mod 1000000007

//*************************TOUGH*************************
//https://www.codingninjas.com/studio/problems/count-derangements_873861?leftPanelTab=0
long long int solvebyrec(int n){
    if(n==1) return 0;
    if(n==2) return 1;
    long long int ans=(n-1)*(solvebyrec(n-1) + solvebyrec(n-2));
    return (ans % 1000000007);
}
long long int solvebymem(int n, vector<long long int> &dp){
    if(n==1) return 0;
    if(n==2) return 1;
    if(dp[n]!=-1) return dp[n];
    dp[n]=((n-1)*(((solvebymem(n-1, dp) % mod) + (solvebymem(n-2, dp) % mod)) % mod) % mod);
    return dp[n];
}
long long int solvebytab(int n){
    vector<long long int> dp(n+1, 0);
    dp[1]=0;
    dp[2]=1;
    for(int i=3; i<=n; i++){
        dp[i]=((i-1)*(((dp[i-1] % mod) + (dp[i-2] % mod)) % mod) % mod);
    }
    return dp[n];
}
long long int solvebyspaceoptimization(int n){
    long long int prev1=0;
    long long int prev2=1;
    for(int i=3; i<=n; i++){
        long long int curr=((i-1)*(((prev1 % mod) + (prev2 % mod)) % mod) % mod);
        prev1=prev2;
        prev2=curr;
    }
    return prev2;
}

//must solve this problem: https://www.codingninjas.com/studio/problems/hat-combination_1799467
long long int countDerangements(int n){
    // long long int ans=solvebyrec(n);

    //vector<long long int> dp(n+1, -1);
    //long long int ans=solvebymem(n, dp);

    //long long int ans=solvebytab(n);

    long long int ans=solvebyspaceoptimization(n);
    return ans;
}
int main(){
    return 0;
}