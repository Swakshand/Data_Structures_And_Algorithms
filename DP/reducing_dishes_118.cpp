#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
// https://leetcode.com/problems/reducing-dishes/
class Solution{
    private:
    int value(vector<int> v){
        int n=v.size(), ans=0;
        for(int i=0; i<n; i++) ans=ans+((i+1)*v[i]);
        return ans;
    }
    void subset(vector<int> &arr, vector<vector<int>> &ans, vector<int> output, int index){
        if(index==arr.size()){
            ans.push_back(output);
            return;
        }
        subset(arr, ans, output, index+1);
        output.push_back(arr[index]);
        subset(arr, ans, output, index+1);
    }
    vector<vector<int>> FindAllSubsets(vector<int> &arr){
        vector<vector<int>> ans;
        vector<int> output;
        subset(arr, ans, output, 0);
        return ans;
    }
    int solvebyrec(vector<int> s){
        sort(s.begin(), s.end());
        int n=s.size(), ans=INT_MIN;
        int ltc=value(s);
        vector<vector<int>> subsets=FindAllSubsets(s);
        for(int i=0; i<subsets.size(); i++){
            ans=max(ans, value(subsets[i]));
        }
        return max(ltc, ans);
    }
    public:
    int maxSatisfaction(vector<int>& satisfaction){
        return solvebyrec(satisfaction);
    }
}; //brute force solution written by me, but exponential in TC and SC

class Solution{
    public:
    int maxSatisfaction(vector<int>& satisfaction){
        int n=satisfaction.size(), ans=0, value=INT_MIN;
        sort(satisfaction.begin(), satisfaction.end());
        for(int i=0; i<n; i++){
            int factor=1;
            for(int j=i; j<n; j++){
                ans=ans + (factor * satisfaction[j]);
                factor+=1;
            }
            value=max(value, ans);
            ans=0;
        }
        return max(0, value);
    }
}; //cant believe it was so simple !!!

class Solution{
    private:
    int solvebyrec(vector<int>& s, int time, int index, int n){
        if(index==n) return 0;
        int include = (s[index]*time) + solvebyrec(s, time+1, index+1, n);
        int exclude = solvebyrec(s, time, index+1, n);
        return max(include, exclude);
    }
    int solvebymem(vector<int>& s, int time, int index, int n, vector<vector<int>> &dp){
        if(index==n) return 0;
        if(dp[time][index]!=-1) return dp[time][index];
        int include = (s[index]*time) + solvebymem(s, time+1, index+1, n, dp);
        int exclude = solvebymem(s, time, index+1, n, dp);
        dp[time][index]=max(include, exclude);
        return dp[time][index];
    }
    int solvebytab(vector<int> &s, int n){
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        for(int index=(n-1); index>=0; index--){
            for(int time=index; time>=0; time--){
                int include = (s[index]*(time+1)) + dp[index+1][time+1];
                int exclude = dp[index+1][time];
                dp[index][time]=max(include, exclude);
            }
        }
        return dp[0][0];
    } //TC:O(N^2) and SC:O(N^2)
    int solvebyspaceoptimization(vector<int> &s, int n){
        vector<int> curr(n+1, 0);
        vector<int> next(n+1, 0);
        for(int index=(n-1); index>=0; index--){
            for(int time=index; time>=0; time--){
                int include = (s[index]*(time+1)) + next[time+1];
                int exclude = next[time];
                curr[time]=max(include, exclude);
            }
            next=curr;
        }
        return next[0];
    }
    public:
    int maxSatisfaction(vector<int>& satisfaction){
        sort(satisfaction.begin(), satisfaction.end());
        int n=satisfaction.size();
        // return solvebyrec(satisfaction, 1, 0, n);

        // vector<vector<int>> dp(n+1, vector<int>(n, -1));
        // return solvebymem(satisfaction, 1, 0, n, dp);

        // return solvebytab(satisfaction, n);
        return solvebyspaceoptimization(satisfaction, n);
    }
}; //solution provided in video, of 2D DP
//HW: find even more space optimized solution using greedy approach

int main(){
    return 0;
}