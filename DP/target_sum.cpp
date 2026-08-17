#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/target-sum/submissions/1366744363/
class Solution {
    private:
    int solverec(vector<int>& nums, int target, int n, int index){
        if(index == -1 and target == 0) return 1;
        if(index == -1) return 0;
        int plus = 0, minus = 0;
        plus += solverec(nums, target - nums[index], n, index-1);
        minus += solverec(nums, target + nums[index], n, index-1);
        return (plus + minus);
    }
    int solvemem(vector<int>& nums, int target, int n, int index, vector<vector<int>>& dp){
        if(index == -1 and target == 0) return 1;
        if(index == -1) return 0;
        if(dp[index][target + 20000] != -1) return dp[index][target + 20000];
        int plus = 0, minus = 0;
        plus += solvemem(nums, target - nums[index], n, index-1, dp);
        minus += solvemem(nums, target + nums[index], n, index-1, dp);
        return dp[index][target + 20000] = (plus + minus);
    }
    public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        // return solverec(nums, target, n, n-1);
        vector<vector<int>> dp(n, vector<int>(100000, -1));
        return solvemem(nums, target, n, n-1, dp);
    }
}; //try to write its tabulation and space optimized approach.

int main(){
    return 0;
}