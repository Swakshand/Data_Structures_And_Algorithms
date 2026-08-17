#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/dice-throw5349/1
class Solution{
    private:
    long long solverec(int faces, int dice, int target){
        if(target < 0 or dice < 0) return 0;
        if(target == 0 and dice == 0) return 1;
        long long ans = 0;
        for(int i=1; i<=faces; i++){
            ans += solverec(faces, dice-1, target-i);
        }
        return ans;
    }
    long long solvemem(int faces, int dice, int target, vector<vector<long long>>& dp){
        if(target < 0 or dice < 0) return 0;
        if(target == 0 and dice == 0) return 1;
        if(dp[dice][target] != -1) return dp[dice][target];
        long long ans = 0;
        for(int i=1; i<=faces; i++){
            ans += solvemem(faces, dice-1, target-i, dp);
        }
        dp[dice][target] = ans;
        return dp[dice][target];
    }
    long long solvetab(int faces, int dice, int target){
        vector<vector<long long>> dp(dice+1, vector<long long>(target+1, 0));
        dp[0][0] = 1;
        for(int d=1; d<=dice; d++){
            for(int t=1; t<=target; t++){
                long long ans = 0;
                for(int f=1; f<=faces; f++){
                    if(t-f >= 0) ans += dp[d-1][t-f];
                }
                dp[d][t] = ans;
            }
        }
        return dp[dice][target];
    }
    long long solveso(int faces, int dice, int target){
        // vector<vector<long long>> dp(dice+1, vector<long long>(target+1, 0));
        vector<long long> prev(target+1, 0);
        vector<long long> curr(target+1, 0);
        prev[0] = 1;
        for(int d=1; d<=dice; d++){
            for(int t=1; t<=target; t++){
                long long ans = 0;
                for(int f=1; f<=faces; f++){
                    if(t-f >= 0) ans += prev[t-f];
                }
                curr[t] = ans;
            }
            prev = curr;
        }
        return prev[target];
    }
    public:
    long long noOfWays(int m, int n, int x){
        // return solverec(m, n, x);
        // vector<vector<long long>> dp(n+1, vector<long long>(x+1, -1));
        // return solvemem(m, n, x, dp);
        // return solvetab(m, n, x);
        return solveso(m, n, x);
    }
}; //solution written by me and accepted!

int main(){
    return 0;
}