#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/longest-arithmetic-progression1019/1
//Absolute brute force: find every AP, and then return length of longest one. Find every possible pair of numbers, find their common diff,
//and then find the entire AP. TC: almost O(N^3)

//brute force code written by me, gave TLE for both functions:
class Solution{
    private:
    int solverec(vector<int>& arr, int n, int index, vector<int> v){
        if(index >= n) return 0;
        int include = 0, exclude = 0, size = v.size();
        if(size >= 2){
            exclude = solverec(arr, n, index+1, v);
            if((arr[index] - v[size - 1]) == (v[size - 1] - v[size - 2])){
                v.push_back(arr[index]);
                include = 1 + solverec(arr, n, index+1, v);
            }
        }
        else{
            exclude = solverec(arr, n, index+1, v);
            v.push_back(arr[index]);
            include = 1 + solverec(arr, n, index+1, v);
        }
        return max(include, exclude);
    }
    int solvemem(vector<int>& arr, int n, int index, vector<int> v, map<pair<vector<int>, int>, int>& dp){
        if(index >= n) return 0;
        if(dp[make_pair(v, index)] != 0) return dp[make_pair(v, index)];
        int include = 0, exclude = 0, size = v.size();
        if(size >= 2){
            exclude = solvemem(arr, n, index+1, v, dp);
            if((arr[index] - v[size - 1]) == (v[size - 1] - v[size - 2])){
                v.push_back(arr[index]);
                include = 1 + solvemem(arr, n, index+1, v, dp);
            }
        }
        else{
            exclude = solvemem(arr, n, index+1, v, dp);
            v.push_back(arr[index]);
            include = 1 + solvemem(arr, n, index+1, v, dp);
        }
        dp[make_pair(v, index)] = max(include, exclude);
        return dp[make_pair(v, index)];
    }
    public:
    int lengthOfLongestAP(vector<int>& arr){
        int n = arr.size();
        vector<int> v;
        // return solverec(arr, n, 0, v);
        map<pair<vector<int>, int>, int> dp;
        return solvemem(arr, n, 0, v, dp);
    }
};

//another brute force approach. 1111/1115 TCs were passed from rec. approach. But mem approach gave MLE:
class Solution{
    private:
    int solverec(vector<int>& arr, int n, int index, int prev, int diff){
        if(index >= n) return 0;
        int include = 0, exclude = 0;
        if(prev == 0){
            exclude = solverec(arr, n, index+1, prev, diff);
            include = 1 + solverec(arr, n, index+1, arr[index], diff);
        }
        else if(diff == 0){
            exclude = solverec(arr, n, index+1, prev, diff);
            include = 1 + solverec(arr, n, index+1, arr[index], arr[index] - prev);
        }
        else{
            exclude = solverec(arr, n, index+1, prev, diff);
            if((arr[index] - prev) == diff){
                include = 1 + solverec(arr, n, index+1, arr[index], diff);
            }
        }
        return max(include, exclude);
    }
    int solvemem(vector<int>& arr, int n, int index, int prev, int diff, vector<vector<vector<int>>>& dp){
        if(index >= n) return 0;
        if(dp[index][prev][diff] != -1) return dp[index][prev][diff];
        int include = 0, exclude = 0;
        if(prev == 0){
            exclude = solvemem(arr, n, index+1, prev, diff, dp);
            include = 1 + solvemem(arr, n, index+1, arr[index], diff, dp);
        }
        else if(diff == 0){
            exclude = solvemem(arr, n, index+1, prev, diff, dp);
            include = 1 + solvemem(arr, n, index+1, arr[index], arr[index] - prev, dp);
        }
        else{
            exclude = solvemem(arr, n, index+1, prev, diff, dp);
            if((arr[index] - prev) == diff){
                include = 1 + solvemem(arr, n, index+1, arr[index], diff, dp);
            }
        }
        dp[index][prev][diff] = max(include, exclude);
        return dp[index][prev][diff];
    }
    public:
    int lengthOfLongestAP(vector<int>& arr){
        int n = arr.size();
        // return solverec(arr, n, 0, 0, 0);
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(10001, vector<int>(10001, -1)));
        return solvemem(arr, n, 0, 0, 0, dp);
    }
};


//Iterative code witten by me and accepted (Brute-Force):
class Solution{
    public:
    int lengthOfLongestAP(vector<int>& arr){
        int n = arr.size();
        if(n <= 2) return n;
        int ans = 2;
        for(int i=0; i<n-1; i++){
            for(int j=i+1; j<n; j++){
                int diff = arr[j] - arr[i], prev_element = arr[j], count = 2;
                for(int k=j+1; k<n; k++){
                    if(arr[k] - prev_element > diff) break;
                    if(arr[k] - prev_element == diff){
                        count++;
                        ans = max(ans, count);
                        prev_element = arr[k];
                    }
                }
            }
        }
        return ans;
    }
};

//solution provided in video:
class Solution{
    private:
    int solverec(vector<int>& arr, int n, int index, int diff, vector<unordered_map<int, int>>& dp){
        if(index >= n) return 0;
        if(dp[index].count(diff)) return dp[index][diff];
        int ans = 0;
        for(int i=index; i<n; i++){
            if(arr[i] - arr[index - 1] == diff) ans = 1 + solverec(arr, n, i+1, diff, dp);
        }
        return dp[index][diff] = ans;
    }
    public:
    int lengthOfLongestAP(vector<int>& arr){
        int n = arr.size();
        if(n <= 2) return n;
        int ans = 2;
        for(int i=0; i<n-1; i++){
            for(int j=i+1; j<n; j++){
                int diff = arr[j] - arr[i];
                vector<unordered_map<int, int>> dp(n+1);
                ans = max(ans, 2 + solverec(arr, n, j+1, diff, dp));
            }
        }
        return ans;
    }
}; //top-down approach

class Solution{
    public:
    int lengthOfLongestAP(vector<int>& arr){
        int n = arr.size();
        if(n <= 2) return n;
        int ans = 0;
        unordered_map<int, int> dp[n+1];
        for(int i=1; i<n; i++){
            for(int j=0; j<i; j++){
                int diff = arr[i] - arr[j];
                int cnt = 1;
                if(dp[j].count(diff)) cnt = dp[j][diff]; //check if answer already present
                dp[i][diff] = 1 + cnt;
                ans = max(ans, dp[i][diff]);
            }
        }
        return ans;
    }
}; //bottom-up approach. TC and SC :O(N^2)

int main(){
    return 0;
}