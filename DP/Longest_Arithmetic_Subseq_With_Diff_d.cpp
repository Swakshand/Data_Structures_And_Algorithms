#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/longest-arithmetic-subsequence-of-given-difference/description/
//Absolute Brute Force:
class Solution{
    public:
    int longestSubsequence(vector<int>& arr, int difference){
        int n = arr.size();
        int ans = 1;
        for(int i=0; i<n-1; i++){
            int prev = arr[i], count = 1;
            for(int j=i+1; j<n; j++){
                if(arr[j] - prev == difference){
                    prev = arr[j];
                    count++;
                }
            }
            ans = max(ans, count);
        }
        return ans;
    }
};

//Brute Force code written by me(take or not take logic). Correct logic but Gave MLE:
class Solution{
    private:
    int solverec(vector<int>& arr, int n, int d, int index, int prev){
        if(index >= n) return 0;
        int include = 0, exclude = 0;
        if(prev == -1){
            exclude = solverec(arr, n, d, index+1, prev);
            include = 1 + solverec(arr, n, d, index+1, index);
        }
        else{
            if(arr[index] - arr[prev] == d) include = 1 + solverec(arr, n, d, index+1, index);
            else exclude = solverec(arr, n, d, index+1, prev);
        }
        return max(include, exclude);
    }
    int solvemem(vector<int>& arr, int n, int d, int index, int prev, vector<vector<int>>& dp){
        if(index >= n) return 0;
        if(dp[index][prev+1] != -1) return dp[index][prev+1];
        int include = 0, exclude = 0;
        if(prev == -1){
            exclude = solvemem(arr, n, d, index+1, prev, dp);
            include = 1 + solvemem(arr, n, d, index+1, index, dp);
        }
        else{
            if(arr[index] - arr[prev] == d) include = 1 + solvemem(arr, n, d, index+1, index, dp);
            else exclude = solvemem(arr, n, d, index+1, prev, dp);
        }
        return dp[index][prev+1] = max(include, exclude);
    }
    public:
    int longestSubsequence(vector<int>& arr, int difference){
        int n = arr.size();
        // return solverec(arr, n, difference, 0, -1);
        vector<vector<int>> dp(n, vector<int>(n+1, -1));
        return solvemem(arr, n, difference, 0, -1, dp);
    }
};

//using uordered_map: written by me and accepted on leetcode:
class Solution{
    public:
    int longestSubsequence(vector<int>& arr, int difference){
        int n = arr.size(), ans = 1;
        unordered_map<int, int> m;
        for(int i=0; i<n; i++){
            if(m[arr[i] - difference] == 0) m[arr[i]] = 1;
            else m[arr[i]] = m[arr[i] - difference] + 1;
        }
        for(auto i : m) ans = max(ans, i.second);
        return ans;
    }
}; //94% better TC. TC and SC: O(N)

int main(){
    return 0;
}