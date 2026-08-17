#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/guess-number-higher-or-lower-ii/submissions/1363688982/
class Solution{
    private:
    int solverec(int start, int end){
        if(!(start < end)) return 0;
        int ans = INT_MAX;
        for(int i=start; i<=end; i++){
            int cost = i + max(solverec(start, i-1), solverec(i+1, end));
            ans = min(ans, cost);
        }
        return ans;
    }
    int solvemem(int start, int end, vector<vector<int>>& dp){
        if(!(start < end)) return 0;
        if(dp[start][end] != -1) return dp[start][end];
        int ans = INT_MAX;
        for(int i=start; i<=end; i++){
            int cost = i + max(solvemem(start, i-1, dp), solvemem(i+1, end, dp));
            ans = min(ans, cost);
        }
        return dp[start][end] = ans;
    }
    int solvetab(int n){
        vector<vector<int>> dp(n+2, vector<int>(n+2, 0));
        for(int start=n; start>=1; start--){
            for(int end=start; end<=n; end++){
                if(start == end) dp[start][end] = 0;
                else{
                    int ans = INT_MAX;
                    for(int i=start; i<=end; i++){
                        int cost = i + max(dp[start][i-1], dp[i+1][end]);
                        ans = min(ans, cost);
                    }
                    dp[start][end] = ans;
                }
            }
        }
        return dp[1][n];
    } //TC; O(N^2) and SC: O(N^2)
    public:
    int getMoneyAmount(int n){
        // return solverec(1, n);
        // vector<vector<int>> dp(n+1, vector<int>(n+1, -1));
        // return solvemem(1, n, dp);
        return solvetab(n);
    }
}; //written by me and accepted.

int main(){
    return 0;
}