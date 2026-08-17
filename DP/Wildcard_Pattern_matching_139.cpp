#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/wildcard-matching/
class Solution{
    private:
    int solverec(string s, string p, int i, int j){
        if(i == -1 and j == -1) return 1;
        if(j == -1 and i != -1) return 0;
        if(i == -1 and j != -1){
            for(int k=j; k>=0; k--){
                if(p[k] != '*') return 0;
            }
            return 1;
        }
        int ans = 0;
        if(p[j] == '?'){
            ans = 1 and solverec(s, p, i-1, j-1);
        }
        else if(p[j] == '*'){
            ans = solverec(s, p, i-1, j) or solverec(s, p, i, j-1);
        }
        else{
            if(s[i] == p[j]) ans = 1 and solverec(s, p, i-1, j-1);
            else ans = 0;
        }
        return ans;
    }
    int solvemem(string s, string p, int i, int j, vector<vector<int>>& dp){
        if(i == -1 and j == -1) return 1;
        if(j == -1 and i != -1) return 0;
        if(i == -1 and j != -1){
            for(int k=j; k>=0; k--){
                if(p[k] != '*') return 0;
            }
            return 1;
        }
        if(dp[i][j] != -1) return dp[i][j];
        int ans = 0;
        if(p[j] == '?'){
            ans = 1 and solvemem(s, p, i-1, j-1, dp);
        }
        else if(p[j] == '*'){
            ans = solvemem(s, p, i-1, j, dp) or solvemem(s, p, i, j-1, dp);
        }
        else{
            if(s[i] == p[j]) ans = 1 and solvemem(s, p, i-1, j-1, dp);
            else ans = 0;
        }
        return dp[i][j] = ans;
    }
    int solvetab(string s, string p, int slen, int plen){
        vector<vector<int>> dp(slen+1, vector<int>(plen+1, 0));
        dp[0][0] = 1;
        for(int j=1; j<=plen; j++){
            bool check = 1;
            for(int k=j-1; k>=0; k--){
                if(p[k] != '*'){dp[0][j] = 0; check = 0; break;}
            }
            if(check) dp[0][j] = 1;
        }
        for(int i=1; i<=slen; i++){
            for(int j=1; j<=plen; j++){
                int ans = 0;
                if(p[j-1] == '?'){
                    ans = 1 and dp[i-1][j-1];
                }
                else if(p[j-1] == '*'){
                    ans = dp[i-1][j] or dp[i][j-1];
                }
                else{
                    if(s[i-1] == p[j-1]) ans = 1 and dp[i-1][j-1];
                    else ans = 0;
                }
                dp[i][j] = ans;
            }
        }
        return dp[slen][plen];
    }
    int solveso(string s, string p, int slen, int plen){
        vector<int> curr(plen+1, 0);
        vector<int> prev(plen+1, 0);
        prev[0] = 1;
        for(int j=1; j<=plen; j++){
            bool check = 1;
            for(int k=j-1; k>=0; k--){
                if(p[k] != '*'){prev[j] = 0; check = 0; break;}
            }
            if(check) prev[j] = 1;
        }
        for(int i=1; i<=slen; i++){
            for(int j=1; j<=plen; j++){
                int ans = 0;
                if(p[j-1] == '?'){
                    ans = 1 and prev[j-1];
                }
                else if(p[j-1] == '*'){
                    ans = prev[j] or curr[j-1];
                }
                else{
                    if(s[i-1] == p[j-1]) ans = 1 and prev[j-1];
                    else ans = 0;
                }
                curr[j] = ans;
            }
            prev = curr;
        }
        return prev[plen];
    }
    public:
    bool isMatch(string s, string p){
        int slen = s.length(), plen = p.length();
        // return solverec(s, p, slen-1, plen-1);
        // vector<vector<int>> dp(slen, vector<int>(plen, -1));
        // return solvemem(s, p, slen-1, plen-1, dp);
        // return solvetab(s, p, slen, plen);
        return solveso(s, p, slen, plen);
    }
}; //system phat gya! TC and SC better than 89%!

int main(){
    return 0;
}