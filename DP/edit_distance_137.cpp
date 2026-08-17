#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/edit-distance/
class Solution{
    private:
    int solverec(string s1, string s2, int n1, int n2, int i, int j){
        if(j == n2) return (n1 - i);
        if(i == n1) return (n2 - j);
        int ans = INT_MAX;
        if(s1[i] == s2[j]) ans = solverec(s1, s2, n1, n2, i+1, j+1);
        else{
            int ans1 = 1 + solverec(s1, s2, n1, n2, i+1, j+1);
            int ans2 = 1 + solverec(s1, s2, n1, n2, i+1, j);
            int ans3 = 1 + solverec(s1, s2, n1, n2, i, j+1);
            ans = min(ans1, min(ans2, ans3));
        }
        return ans;
    } //24/1146 TCs passed then MLE!
    int solvemem(string s1, string s2, int n1, int n2, int i, int j, vector<vector<int>>& dp){
        if(j == n2) return (n1 - i);
        if(i == n1) return (n2 - j);
        if(dp[i][j] != -1) return dp[i][j];
        int ans = INT_MAX;
        if(s1[i] == s2[j]) ans = solvemem(s1, s2, n1, n2, i+1, j+1, dp);
        else{
            int ans1 = 1 + solvemem(s1, s2, n1, n2, i+1, j+1, dp);
            int ans2 = 1 + solvemem(s1, s2, n1, n2, i+1, j, dp);
            int ans3 = 1 + solvemem(s1, s2, n1, n2, i, j+1, dp);
            ans = min(ans1, min(ans2, ans3));
        }
        return dp[i][j] = ans;
    } //TC better than 21% & SC better than 8%.
    int solvetab(string s1, string s2, int n1, int n2){
        vector<vector<int>> dp(n1+1, vector<int>(n2+1, 0));
        for(int i=0; i<n1; i++) dp[i][n2] = n1 - i;
        for(int j=0; j<n2; j++) dp[n1][j] = n2 - j;
        for(int i=n1-1; i>=0; i--){
            for(int j=n2-1; j>=0; j--){
                int ans = INT_MAX;
                if(s1[i] == s2[j]) ans = dp[i+1][j+1];
                else{
                    int ans1 = 1 + dp[i+1][j+1];
                    int ans2 = 1 + dp[i+1][j];
                    int ans3 = 1 + dp[i][j+1];
                    ans = min(ans1, min(ans2, ans3));
                }
                dp[i][j] = ans;
            }
        }
        return dp[0][0];
    } //TC better than 93% & SC better than 24%.
    int solveso(string s1, string s2, int n1, int n2){
        // vector<vector<int>> dp(n1+1, vector<int>(n2+1, 0));
        vector<int> next(n2+1, 0);
        vector<int> curr(n2+1, 0);
        // for(int i=0; i<n1; i++) dp[i][n2] = n1 - i;
        for(int j=0; j<n2; j++) next[j] = n2 - j;
        for(int i=n1-1; i>=0; i--){
            curr[n2] = n1 - i;
            for(int j=n2-1; j>=0; j--){
                int ans = INT_MAX;
                if(s1[i] == s2[j]) ans = next[j+1];
                else{
                    int ans1 = 1 + next[j+1];
                    int ans2 = 1 + next[j];
                    int ans3 = 1 + curr[j+1];
                    ans = min(ans1, min(ans2, ans3));
                }
                curr[j] = ans;
            }
            next = curr;
        }
        return next[0];
    }
    public:
    int minDistance(string word1, string word2){
        int n1 = word1.length(), n2 = word2.length();
        if(n1 == 0) return n2;
        if(n2 == 0) return n1;
        // return solverec(word1, word2, n1, n2, 0, 0);
        // vector<vector<int>> dp(n1, vector<int>(n2, -1));
        // return solvemem(word1, word2, n1, n2, 0, 0, dp);
        // return solvetab(word1, word2, n1, n2);
        return solveso(word1, word2, n1, n2);
    }
}; //written by me and accepted

int main(){
    return 0;
}