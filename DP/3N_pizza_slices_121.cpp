#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/pizza-with-3n-slices/
class Solution {
    private:
    int solverec(vector<int>& slices){
        int n = slices.size();
        if(n == 3) return max(slices[0], max(slices[1], slices[2]));
        int ans = 0, size;
        for(int i=0; i<n; i++){
            vector<int> v = slices;
            if(i == 0){
                v.erase(v.begin());
                v.erase(v.begin());
                size = v.size();
                v.erase(v.begin() + size - 1);
            }
            else if(i == n-1){
                v.erase(v.end());
                v.erase(v.end());
                v.erase(v.begin());
            }
            else{
                v.erase(v.begin() + i - 1);
                v.erase(v.begin() + i - 1);
                v.erase(v.begin() + i - 1);
            }
            ans = max(ans, slices[i] + solverec(v));
        }
        return ans;
    }
    int solvemem(vector<int>& slices, map<vector<int>, int>& dp){
        int n = slices.size();
        if(n == 3) return max(slices[0], max(slices[1], slices[2]));
        if(dp[slices] != 0) return dp[slices];
        int ans = 0, size;
        for(int i=0; i<=n/2; i++){
            vector<int> v = slices;
            if(i == 0){
                v.erase(v.begin());
                v.erase(v.begin());
                size = v.size();
                v.erase(v.begin() + size - 1);
            }
            else if(i == n-1){
                v.erase(v.end());
                v.erase(v.end());
                v.erase(v.begin());
            }
            else{
                v.erase(v.begin() + i - 1);
                v.erase(v.begin() + i - 1);
                v.erase(v.begin() + i - 1);
            }
            ans = max(ans, slices[i] + solvemem(v, dp));
        }
        dp[slices] = ans;
        return dp[slices];
    }
    public:
    int maxSizeSlices(vector<int>& slices) {
        // return solverec(slices);
        map<vector<int>, int> dp;
        return solvemem(slices, dp);
    }
}; //brute force code written by me, but only 27/64 TCs passed, then TLE.

//Just Stupid Man !!!
//This Q is a very very simple variant of Max. sum of Non-adjescent elements/ House robbery problem
class Solution {
public:
    int solverec(vector<int>& slices, int index, int n){
        if(n == 0 || index >= slices.size()) return 0;
        int include=slices[index] + solverec(slices, index+2, n-1);
        int exclude=solverec(slices, index+1, n);
        return max(include, exclude);
    }
    int solvemem(vector<int>& slices, int index, int n, vector<vector<int>>& dp){
        if(n == 0 || index >= slices.size()) return 0;
        if(dp[index][n] != -1) return dp[index][n];
        int include=slices[index] + solvemem(slices, index+2, n-1, dp);
        int exclude=solvemem(slices, index+1, n, dp);
        dp[index][n] = max(include, exclude);
        return dp[index][n];
    }
    int solvetab(vector<int>& slices){
        int size=slices.size();
        vector<vector<int>> dp(size+2, vector<int>(((size+1)/3)+1, 0));
        for(int index=size-1; index>=0; index--){
            for(int n=1; n<=min((size - index + 1)/2, (size+1)/3); n++){
                int include=slices[index] + dp[index+2][n-1];
                int exclude=dp[index+1][n];
                dp[index][n] = max(include, exclude);
            }
        }
        return dp[0][(size+1)/3];
    }
    int solveso(vector<int>& slices){
        int size=slices.size();
        vector<int> curr(((size+1)/3)+1, 0);
        vector<int> prev1(((size+1)/3)+1, 0);
        vector<int> prev2(((size+1)/3)+1, 0);
        for(int index=size-1; index>=0; index--){
            for(int n=1; n<=min((size - index + 1)/2, (size+1)/3); n++){
                int include=slices[index] + prev2[n-1];
                int exclude=prev1[n];
                curr[n] = max(include, exclude);
            }
            prev2=prev1;
            prev1=curr;
        }
        return prev1[(size+1)/3];
    }

    int maxSizeSlices(vector<int>& slices) {
        int n = slices.size();
        vector<int> first, second;
        for(int i=0; i<n; i++){
            if(i != n-1) first.push_back(slices[i]);
            if(i != 0) second.push_back(slices[i]);
        }
        // int ans1=solverec(first,0,n/3);
        // int ans2=solverec(second,0,n/3);

        // vector<vector<int>> dp1(n, vector<int>((n/3)+1, -1));
        // int ans1=solvemem(first,0,n/3,dp1);
        // vector<vector<int>> dp2(n, vector<int>((n/3)+1, -1));
        // int ans2=solvemem(second,0,n/3,dp2);

        // int ans1=solvetab(first);
        // int ans2=solvetab(second);

        int ans1=solveso(first);
        int ans2=solveso(second);
        return max(ans1, ans2);
    }
}; //accepted with almost 100% better TC and SC(V. easy solution)
int main(){
    return 0;
}

int solve(int index, int endindex, vector<int>& slices, int n ) {
    //base case
    if(n == 0 || index >= endindex) return 0;
    int take = slices[index] + solve(index+2, endindex, slices, n-1);
    int notTake = 0 + solve(index+1, endindex, slices, n);
    return max(take, notTake);
}
int maxSizeSlices (vector<int>& slices) {
    int k = slices.size();
    int case1 = solve(0, k-2, slices, k/3);
    int case2 = solve(1, k-1, slices, k/3);
    return max(case1, case2);
} //soln given in video