#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/minimum-cost-tree-from-leaf-values/
#define ll long long
class Solution{
    private:
    int findmax(vector<int>& arr, int n, int s, int e){
        int maxi = 0;
        for(int i=s; i<=e; i++) maxi = max(maxi, arr[i]);
        return maxi;
    }
    int solverec(vector<int>& arr, int n, int start, int end){
        if(start == end) return 0;
        int ans = INT_MAX;
        for(int i=start+1; i<=end; i++){
            int sum = 0;
            int leftmax = findmax(arr, n, start, i-1);
            int rightmax = findmax(arr, n, i, end);
            sum = sum + (leftmax * rightmax) + solverec(arr, n, start, i-1) + solverec(arr, n, i, end);
            ans = min(ans, sum);
        }
        return ans;
    }
    int solvemem(vector<int>& arr, int n, int start, int end, vector<vector<int>>& dp){
        if(start == end) return 0;
        if(dp[start][end] != -1) return dp[start][end];
        int ans = INT_MAX;
        for(int i=start+1; i<=end; i++){
            int sum = 0;
            int leftmax = findmax(arr, n, start, i-1);
            int rightmax = findmax(arr, n, i, end);
            sum = sum + (leftmax * rightmax) + solvemem(arr, n, start, i-1, dp) + solvemem(arr, n, i, end, dp);
            ans = min(ans, sum);
        }
        return dp[start][end] = ans;
    }
    int solvetab(vector<int>& arr, int n){
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        for(int start=n-1; start>=0; start--){
            for(int end=0; end<=n-1; end++){
                int ans = INT_MAX;
                for(int i=start+1; i<=end; i++){
                    int sum = 0;
                    int leftmax = findmax(arr, n, start, i-1);
                    int rightmax = findmax(arr, n, i, end);
                    sum = sum + (leftmax * rightmax) + dp[start][i-1] + dp[i][end];
                    ans = min(ans, sum);
                }
                dp[start][end] = ans;
            }
        }
        return dp[0][n-1];
    } //runtime error in tabulation approach. Must try the tabulation approach
    public:
    int mctFromLeafValues(vector<int>& arr){
        int n = arr.size();
        // return solverec(arr, n, 0, n-1);
        // vector<vector<int>> dp(n, vector<int>(n, -1));
        // return solvemem(arr, n, 0, n-1, dp);
        return solvetab(arr, n);
    }
}; //TC: 65% better.

int main(){
    return 0;
}