#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/longest-palindromic-subsequence/description/
class Solution{
    private:
    int solverec(string s, int n, int i, int j){
        if((i > j) or (i >= n) or (j < 0)) return 0;
        if(i == j) return 1;
        int ans = 0;
        if(s[i] == s[j]) ans = 2 + solverec(s, n, i+1, j-1);
        else{
            int ans1 = solverec(s, n, i+1, j);
            int ans2 = solverec(s, n, i, j-1);
            ans = max(ans1, ans2);
        }
        return ans;
    } //gave MLE after 61/86 TCs!
    int solvemem(string s, int n, int i, int j, vector<vector<int>>& dp){
        if((i > j) or (i >= n) or (j < 0)) return 0;
        if(i == j) return 1;
        if(dp[i][j] != -1) return dp[i][j];
        int ans = 0;
        if(s[i] == s[j]) ans = 2 + solvemem(s, n, i+1, j-1, dp);
        else{
            int ans1 = solvemem(s, n, i+1, j, dp);
            int ans2 = solvemem(s, n, i, j-1, dp);
            ans = max(ans1, ans2);
        }
        return dp[i][j] = ans;
    } //MLE after 71/86 TCs!
    int solvetab(string s, int n){
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        int i = 0, j = 0;
        while(i<=n and j<=n){
            dp[i][j] = 1;
            i++; j++;
        }
        int maxlen = 0;
        for(int i=n-1; i>=0; i--){
            for(int j=0; j<n; j++){
                int ans = 0;
                if(s[i] == s[j] and i >= j) ans = 2 + dp[i+1][j-1];
                else{
                    int ans1 = 0, ans2 = 0;
                    if(i+1 >= j) ans1 = dp[i+1][j];
                    if(i+1 >= j) ans2 = dp[i][j-1];
                    ans = max(ans1, ans2);
                }
                dp[i][j] = ans;
                maxlen = max(maxlen, ans);
            }
        }
        return maxlen;
    } //Runtime error!
    public:
    int longestPalindromeSubseq(string s){
        int n = s.length();
        // return solverec(s, n, 0, n-1);
        // vector<vector<int>> dp(n, vector<int>(n, -1));
        // return solvemem(s, n, 0, n-1, dp);
        return solvetab(s, n);
    }
}; //Code written by me but gave some runtime errors.

//approach 1: brute force: generate & store all subseq., and then find longest palindromic subseq.

//approach 2: above code

//approach 3: most optimal:
//If we reverse the string and then find out longest common subsequence of both strings, we will get longest palindromic subsequence:

int main(){
    return 0;
}