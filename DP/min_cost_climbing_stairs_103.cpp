#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/count-ways-to-reach-nth-stairs_798650?leftPanelTab=0
// V. imp question: Count Ways To Reach The N-th Stairs
long long ways(int n, vector<long long> &dp, long long mod){
    if(n==1 || n==2) return n;
    if(dp[n]!=-1) return dp[n];
    dp[n]=(ways(n-1, dp, mod) % mod) + (ways(n-2, dp, mod) % mod);
    return dp[n];
}
int countDistinctWays(int nStairs){
    if(nStairs==0) return 1;
    long long mod=(pow(10, 9) + 7);
    vector<long long> dp(nStairs+1, -1);
    long long ans=ways(nStairs, dp, mod) % mod;
    return ans;
} //top-down approach

int countDistinctWays(int nStairs){
    long long mod=(pow(10, 9) + 7);
    vector<long long> dp(nStairs+1);
    dp[0]=dp[1]=1;
    dp[2]=2;
    if(nStairs<=2) return dp[nStairs];
    for(int i=3; i<=nStairs; i++) dp[i]=(dp[i-1] % mod) + (dp[i-2] % mod);
    long long ans=dp[nStairs] % mod;
    return ans;
} //bottom-up approach

//https://leetcode.com/problems/min-cost-climbing-stairs/
class Solution{
    private:
    int solve(int index, vector<int> cost, int n, vector<int> &dp){
        if(index>=n) return 0;
        if(dp[index] != -1) return dp[index];
        dp[index]=(cost[index] + min(solve(index+1, cost, n, dp), solve(index+2, cost, n, dp)));
        return dp[index];
    }
    public:
    int minCostClimbingStairs(vector<int>& cost){
        int n=cost.size();
        vector<int> dp(n, -1);
        int mincost=min(solve(0, cost, n, dp), solve(1, cost, n, dp));
        return mincost;
    }
}; //poor TC because of top-down approach

class Solution{
    public:
    int minCostClimbingStairs(vector<int>& cost){
        int n=cost.size();
        vector<int> dp(n+2);
        dp[n]=dp[n+1]=0;
        for(int i=n-1; i>=0; i--) dp[i]=cost[i] + min(dp[i+1], dp[i+2]);
        return min(dp[0], dp[1]);
    }
}; //bottom up DP(gave best TC here)

class Solution{
    public:
    int minCostClimbingStairs(vector<int>& cost){
        int n=cost.size(), after1=0, after2=0, curr=0;
        for(int i=n-1; i>=0; i--){
            curr=cost[i] + min(after1, after2);
            after2=after1;
            after1=curr;
        }  
        return min(after2, after1);
    }
}; //space optimization(good work)

int main(){
    return 0;
}