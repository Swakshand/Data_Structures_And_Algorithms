/*
DP: Those who forget their past, are condemned to repeat it!
There are a few approaches to solve questions using DP:
1) Top-Down approach: recursion + memorization(to store the value of subproblems in a map/table)
2) Bottom-Up approach: Tabulation method
3) final stage after there approaches: space optimization

we use dp when there is a case of overlaping subproblems;
there are 2 cases when we use DP: 1) we find the optimum solution of a bigger problem using the optimum solution of its subproblems.
2) there must be overlaping subproblems in the given problem
*/

//we take the example of fibonacci series using recursion, and we convert a rceursive solution to a DP solution, using a top-down approach
//this is recursion + memorization
#include<bits/stdc++.h>
using namespace std;

int fib(int n, vector<int> &dp){
    if(n<=1)
        return n;
    if(dp[n] != -1)  //step3
        return dp[n];
    dp[n]=fib(n-1, dp)+fib(n-2, dp);  //step2
    return dp[n];
}
int main(){
    int n;
    cin>>n;
    vector<int> dp(n+1);
    for(int i=0; i<=n; i++)  //step1
        dp[i]=-1;
    cout<<fib(n, dp)<<endl;
    return 0;
} //TC: O(N), which is best for this problem, 
//SC:O(N)(due to dp array) + O(N)(bcz of recursion stack space)

//now, the same solution using bottom-up(tabulation) approach is:
int fib(int n){
    vector<int> dp(n+1);
    dp[0]=0;
    dp[1]=1;
    for(int i=2; i<=n; i++)
        dp[i]=dp[i-1]+dp[i-2];
    return dp[n];
} //here, TC:O(N) and SC:O(N)

int fib(int n){
    int prev1=0;
    int prev2=1;
    if(n==0)
        return 0;
    for(int i=2; i<=2; i++){
        int curr=prev1+prev2;
        prev1=prev2;
        prev2=curr;
    }
    return prev2;
} //TC:O(N), and SC:O(1). the best possible solution
int main(){
    return 0;
}