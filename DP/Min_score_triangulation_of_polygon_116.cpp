#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//*******************************TOUGH******************************
//https://leetcode.com/problems/minimum-score-triangulation-of-polygon/
class Solution{
    private:
    int solvebyrec(vector<int>& values, vector<int> vertices){
        int n=vertices.size();
        if(n==3){
            return (values[vertices[0]-1] * values[vertices[1]-1] * values[vertices[2]-1]);
        }
        int mini=INT_MAX;
        vector<int> ref=vertices;
        for(int i=1; i<=n; i++){
            int area=INT_MAX;
            if(i==1) area=values[vertices[0]-1] * values[vertices[1]-1] * values[vertices[n-1]-1];
            else if(i==n) area=values[vertices[n-2]-1] * values[vertices[n-1]-1] * values[vertices[0]-1];
            else area=values[vertices[i-2]-1] * values[vertices[i-1]-1] * values[vertices[i]-1];
            ref.erase(ref.begin()+i-1);
            int ans=solvebyrec(values, ref);
            mini=min(mini, ans+area);
            ref=vertices;
        }
        return mini;
    }
    int solvebymem(vector<int>& values, vector<int> vertices, map<vector<int>, int> &dp){
        int n=vertices.size();
        if(n==3){
            return (values[vertices[0]-1] * values[vertices[1]-1] * values[vertices[2]-1]);
        }
        if(dp[vertices]!=0) return dp[vertices];
        int mini=INT_MAX;
        vector<int> ref=vertices;
        for(int i=1; i<=n; i++){
            int area=INT_MAX;
            if(i==1) area=values[vertices[0]-1] * values[vertices[1]-1] * values[vertices[n-1]-1];
            else if(i==n) area=values[vertices[n-2]-1] * values[vertices[n-1]-1] * values[vertices[0]-1];
            else area=values[vertices[i-2]-1] * values[vertices[i-1]-1] * values[vertices[i]-1];
            ref.erase(ref.begin()+i-1);
            int ans=solvebymem(values, ref, dp);
            mini=min(mini, ans+area);
            ref=vertices;
        }
        dp[vertices]=mini;
        return dp[vertices];
    }
    public:
    int minScoreTriangulation(vector<int>& values){
        int n=values.size();
        vector<int> vertices;
        for(int i=1; i<=n; i++) vertices.push_back(i);
        //int ans=solvebyrec(values, vertices);
        map<vector<int>, int> dp;
        int ans=solvebymem(values, vertices, dp);
        return ans;
    }
}; //logically correct, but gave TLE
//this is probably because there are no overlaping subproblems acc. to my code

class Solution{
    private:
    int solvebyrec(vector<int>& values, int start, int end){
        if(start+1==end) return 0;
        if(start+2==end) return (values[start] * values[start+1] * values[start+2]);
        int mini=INT_MAX;
        for(int k=start+1; k<end; k++){
            int area1=values[start]*values[end]*values[k];
            int area2=solvebyrec(values, start, k);
            int area3=solvebyrec(values, k, end);
            int area=area1+area2+area3;
            mini=min(mini, area);
        }
        return mini;
    }
    int solvebymem(vector<int>& values, int start, int end, vector<vector<int>> &dp){
        if(start+1==end) return 0;
        //if(start+2==end) return (values[start] * values[start+1] * values[start+2]);
        if(dp[start][end]!=-1) return dp[start][end];
        int mini=INT_MAX;
        for(int k=start+1; k<end; k++){
            int area1=values[start]*values[end]*values[k];
            int area2=solvebymem(values, start, k, dp);
            int area3=solvebymem(values, k, end, dp);
            int area=area1+area2+area3;
            mini=min(mini, area);
        }
        dp[start][end]=mini;
        return dp[start][end];
    }
    int solvebytab(vector<int>& values){
        int n=values.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        for(int i=0; i<n-1; i++) dp[i][i+1]=0;
        for(int start=n-1; start>=0; start--){
            for(int end=start+2; end<n; end++){
                int mini=INT_MAX;
                for(int k=start+1; k<end; k++){
                    int area1=values[start]*values[end]*values[k];
                    int area2=dp[start][k];
                    int area3=dp[k][end];
                    int area=area1+area2+area3;
                    mini=min(mini, area);
                }
                dp[start][end]=mini;
            }
        }
        return dp[0][n-1];
    } //worst case time complexity: O(N^3)
    // no scope of space optimization here
    public:
    int minScoreTriangulation(vector<int>& values){
        int n=values.size();
        //int ans=solvebyrec(values, 0, n-1);
        // vector<vector<int>> dp(n, vector<int>(n, -1));
        // int ans=solvebymem(values, 0, n-1, dp);
        int ans=solvebytab(values);
        return ans;
    }
};


class Solution{
    private:
    int solverec(vector<int> v){
        if(v.size() <= 2) return 0;
        if(v.size() == 3) return (v[0] * v[1] * v[2]);
        int ans = INT_MAX, n = v.size();
        vector<int> vec;
        for(int i=0; i<n; i++){
            int sum = 0;
            for(int j=2; j<n; j++){
                sum += (v[0] * v[j] * v[j-1]);
                vec.assign(v.begin()+j, v.end());
                vec.push_back(v[0]);
                ans = min(ans, sum + solverec(vec));
            }
            v.push_back(v[0]);
            v.erase(v.begin());
        }
        return ans;
    }
    int solvemem(vector<int> v, map<vector<int>, int>& dp){
        if(v.size() <= 2) return 0;
        if(v.size() == 3) return (v[0] * v[1] * v[2]);
        if(dp[v] != 0) return dp[v];
        int ans = INT_MAX, n = v.size();
        vector<int> vec;
        for(int i=0; i<n; i++){
            int sum = 0;
            for(int j=2; j<n; j++){
                sum += (v[0] * v[j] * v[j-1]);
                vec.assign(v.begin()+j, v.end());
                vec.push_back(v[0]);
                ans = min(ans, sum + solvemem(vec, dp));
            }
            v.push_back(v[0]);
            v.erase(v.begin());
        }
        dp[v] = ans;
        return dp[v];
    }
    public:
    int minScoreTriangulation(vector<int>& values){
        // return solverec(values);
        map<vector<int>, int> dp;
        return solvemem(values, dp);
    }
}; //one more approach using resursion and memorization, but gave TLE after 73/94 TCs because there are no overlaping subproblems in this approach.

int main(){
    return 0;
}


































class Solution {
    private:
    int solverec(vector<int>& v, int start, int end){
        if(end <= start+1) return 0;
        if(end == start+2) return (v[start] * v[start+1] * v[start+2]);
        int ans = INT_MAX;
        for(int i=start+1; i<end; i++){
            int score1 = solverec(v, start, i);
            int score2 = solverec(v, i, end);
            int score3 = v[start] * v[end] * v[i];
            ans = min(ans, score1 + score2 + score3);
        }
        return ans;
    }
    int solvemem(vector<int>& v, int start, int end, vector<vector<int>>& dp){
        if(end <= start+1) return 0;
        if(end == start+2) return (v[start] * v[start+1] * v[start+2]);
        if(dp[start][end] != -1) return dp[start][end];
        int ans = INT_MAX;
        for(int i=start+1; i<end; i++){
            int score1 = solvemem(v, start, i, dp);
            int score2 = solvemem(v, i, end, dp);
            int score3 = v[start] * v[end] * v[i];
            ans = min(ans, score1 + score2 + score3);
        }
        dp[start][end] = ans;
        return dp[start][end];
    }
    public:
    int minScoreTriangulation(vector<int>& values) {
        int n = values.size();
        // return solverec(values, 0, n-1);
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return solvemem(values, 0, n-1, dp);
    }
}; //solution written by me and accepted