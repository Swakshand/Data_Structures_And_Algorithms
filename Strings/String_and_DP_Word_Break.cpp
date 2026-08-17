#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/word-break/?envType=study-plan-v2&envId=top-interview-150
class Solution {
    private:
    bool solverec(string& s, vector<set<string>>& dict, int index){
        if(index >= s.length()) return true;
        bool ans = false;
        char init_ch = s[index];
        for(auto i : dict[init_ch - 'a']){
            int len = i.length();
            string str = s.substr(index, len);
            if(i == str){
                ans = ans or solverec(s, dict, index + len);
            }
        }
        return ans;
    }
    bool solvemem(string& s, vector<unordered_set<string>>& dict, int index, vector<int>& dp){
        if(index >= s.length()) return true;
        if(dp[index] != -1) return dp[index];
        bool ans = false;
        char init_ch = s[index];
        for(auto i : dict[init_ch - 'a']){
            int len = i.length();
            string str = s.substr(index, len);
            if(i == str){
                ans = ans or solvemem(s, dict, index + len, dp);
            }
        }
        return dp[index] = ans;
    }
    bool solvetab(string& s, vector<unordered_set<string>>& dict){
        vector<int> dp(s.length()+1, 0);
        dp[s.length()] = 1;
        for(int i=s.length()-1; i>=0; i--){
            bool ans = false;
            char init_ch = s[i];
            for(auto ii : dict[init_ch - 'a']){
                int len = ii.length();
                string str = s.substr(i, len);
                if(ii == str){
                    ans = ans or dp[i + len];
                }
            }
            dp[i] = ans;
        }
        return dp[0];
    }
    public:
    bool wordBreak(string s, vector<string>& wordDict) {
        int n = wordDict.size();
        // vector<set<string>> dict(26);
        vector<unordered_set<string>> dict(26);
        for(int i=0; i<n; i++){
            char ch = wordDict[i][0];
            dict[ch - 'a'].insert(wordDict[i]);
        }
        // bool ans = solverec(s, dict, 0);
        // vector<int> dp(s.length()+1, -1);
        // bool ans = solvemem(s, dict, 0, dp);
        bool ans = solvetab(s, dict);
        return ans;
    }
}; //TC: O(N∗Mn). Better than 100%

//another approach:
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        vector<bool> dp(s.size() + 1, false);
        dp[0] = true;
        unordered_set<string> wordSet(wordDict.begin(), wordDict.end());
        for (int i = 1; i <= s.size(); i++) {
            for (const string& w : wordDict) {
                int start = i - w.length();
                if (start >= 0 && dp[start] && s.substr(start, w.length()) == w) {
                    dp[i] = true;
                    break;
                }
            }
        }
        return dp[s.size()];        
    }
}; //Same approach.

int main(){
    return 0;
}