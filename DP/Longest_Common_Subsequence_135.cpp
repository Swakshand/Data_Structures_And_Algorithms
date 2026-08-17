#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/longest-common-subsequence/
class Solution{
    private:
    int solverec(string text1, string text2, int n1, int n2, int i, int j){
        if(i >= n1 or j >= n2) return 0;
        int ans = 0;
        if(text1[i] == text2[j]) ans = 1 + solverec(text1, text2, n1, n2, i+1, j+1);
        else{
            int ans1 = solverec(text1, text2, n1, n2, i+1, j);
            int ans2 = solverec(text1, text2, n1, n2, i, j+1);
            ans = max(ans1, ans2);
        }
        return ans;
    }
    int solvemem(string text1, string text2, int n1, int n2, int i, int j, vector<vector<int>>& dp){
        if(i >= n1 or j >= n2) return 0;
        if(dp[i][j] != -1) return dp[i][j];
        int ans = 0;
        if(text1[i] == text2[j]) ans = 1 + solvemem(text1, text2, n1, n2, i+1, j+1, dp);
        else{
            int ans1 = solvemem(text1, text2, n1, n2, i+1, j, dp);
            int ans2 = solvemem(text1, text2, n1, n2, i, j+1, dp);
            ans = max(ans1, ans2);
        }
        return dp[i][j] = ans;
    }
    int solvetab(string text1, string text2, int n1, int n2){
        vector<vector<int>> dp(n1+1, vector<int>(n2+1, 0));
        for(int i=n1-1; i>=0; i--){
            for(int j=n2-1; j>=0; j--){
                int ans = 0;
                if(text1[i] == text2[j]) ans = 1 + dp[i+1][j+1];
                else ans = max(dp[i+1][j], dp[i][j+1]);
                dp[i][j] = ans;
            }
        }
        return dp[0][0];
    }
    int solveso(string text1, string text2, int n1, int n2){
        vector<int> next(n2+1, 0);
        vector<int> curr(n2+1, 0);
        for(int i=n1-1; i>=0; i--){
            for(int j=n2-1; j>=0; j--){
                int ans = 0;
                if(text1[i] == text2[j]) ans = 1 + next[j+1];
                else ans = max(next[j], curr[j+1]);
                curr[j] = ans;
            }
            next = curr;
        }
        return next[0];
    }
    public:
    int longestCommonSubsequence(string text1, string text2){
        int n1 = text1.length(), n2 = text2.length();
        // return solverec(text1, text2, n1, n2, 0, 0);
        // vector<vector<int>> dp(n1, vector<int>(n2, -1));
        // return solvemem(text1, text2, n1, n2, 0, 0, dp);
        // return solvetab(text1, text2, n1, n2);
        return solveso(text1, text2, n1, n2);
    }
}; //TC: O(N1*N2), better than 94% and SC: O(N2), better than 91.;

int main(){
    return 0;
}