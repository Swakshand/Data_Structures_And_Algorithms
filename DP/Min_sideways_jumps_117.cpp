#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//***********************TOUGH************************
//https://leetcode.com/problems/minimum-sideway-jumps/
class Solution{
    private:
    int solve(vector<int>& obstacles, int start, int n, int lane){
        if(start==(n-1)) return 0;
        int mini=INT_MAX, way1=0, way2=0, way3=0;
        if(lane==1){
            if(obstacles[start+1] != 1) way1=solve(obstacles, start+1, n, 1);
            if(obstacles[start+1] != 2){
                if(obstacles[start]==2 and obstacles[start+1]==1) way2=2+solve(obstacles, start+1, n, 2);
                else way2=1+solve(obstacles, start+1, n, 2);
            }
            if(obstacles[start+1] != 3){
                if(obstacles[start]==3 and obstacles[start+1]==1) way3=2+solve(obstacles, start+1, n, 3);
                else way3=1+solve(obstacles, start+1, n, 3);
            }
            mini=min(way1, min(way2, way3));
        }
        else if(lane==2){
            if(obstacles[start+1] != 2) way2=solve(obstacles, start+1, n, 2);
            if(obstacles[start+1] != 1){
                if(obstacles[start]==1 and obstacles[start+1]==2) way1=2+solve(obstacles, start+1, n, 1);
                else way1=1+solve(obstacles, start+1, n, 1);
            }
            if(obstacles[start+1] != 3){
                if(obstacles[start]==3 and obstacles[start+1]==2) way3=2+solve(obstacles, start+1, n, 3);
                else way3=1+solve(obstacles, start+1, n, 3);
            }
            mini=min(way1, min(way2, way3));
        }
        else{
            if(obstacles[start+1] != 3) way3=solve(obstacles, start+1, n, 3);
            if(obstacles[start+1] != 2){
                if(obstacles[start]==2 and obstacles[start+1]==3) way2=2+solve(obstacles, start+1, n, 2);
                else way2=1+solve(obstacles, start+1, n, 2);
            }
            if(obstacles[start+1] != 1){
                if(obstacles[start]==1 and obstacles[start+1]==3) way1=2+solve(obstacles, start+1, n, 1);
                else way1=1+solve(obstacles, start+1, n, 1);
            }
            mini=min(way1, min(way2, way3));
        }
        return mini;
    }
    public:
    int minSideJumps(vector<int>& obstacles){
        int n=obstacles.size();
        int ans=solve(obstacles, 0, n, 2);
        return ans;
    }
}; //logically correct according to me, but gave wrong answer on testcases

class Solution{
    private:
    int solvebyrec(vector<int>& o, int n, int currpos, int currlane){
        if(currpos==n) return 0;
        if(o[currpos+1]!=currlane){
            return solvebyrec(o, n, currpos+1, currlane);
        }
        else{
            int ans=1e9;
            for(int i=1; i<=3; i++){
                if(i!=currlane and o[currpos]!=i){
                    ans=min(ans, 1+solvebyrec(o, n, currpos, i));
                }
            }
            return ans;
        }
    }
    int solvebymem(vector<int>& o, int n, int currpos, int currlane, vector<vector<int>> &dp){
        if(currpos==n) return 0;
        if(dp[currlane][currpos]!=-1) return dp[currlane][currpos];
        if(o[currpos+1]!=currlane){
            dp[currlane][currpos]=solvebymem(o, n, currpos+1, currlane, dp);
            return dp[currlane][currpos];
        }
        else{
            int ans=1e9;
            for(int i=1; i<=3; i++){
                if(i!=currlane and o[currpos]!=i){
                    ans=min(ans, 1+solvebymem(o, n, currpos, i, dp));
                }
            }
            dp[currlane][currpos]=ans;
            return dp[currlane][currpos];
        }
    }
    int solvebytab(vector<int> &o, int n){
        vector<vector<int>> dp(4, vector<int>(n, 1e8));
        for(int i=0; i<=3; i++) dp[i][n]=0; //base case
        for(int currpos=n-1; currpos>=0; currpos--){
            for(int currlane=1; currlane>=3; currlane++){
                if(o[currpos+1]!=currlane){
                    dp[currlane][currpos]=dp[currlane][currpos+1];
                }
                else{
                    int ans=1e8;
                    for(int i=1; i<=3; i++){
                        if(currlane!=i and o[currpos]!=i){
                            ans=min(ans, 1+dp[i][currpos+1]); //this is the most imp. step. understand why we did +1 here
                        }
                    }
                    dp[currlane][currpos]=ans;
                }
            }
        }
        return min(dp[2][0], min(1+dp[1][0], 1+dp[3][0]));
    }
    int solvebySO(vector<int> &o, int n){
        vector<int> curr(4, 1e9);
        vector<int> next(4, 1e9);
        for(int i=0; i<=3; i++) next[i]=0; //base case
        for(int currpos=n-1; currpos>=0; currpos--){
            for(int currlane=1; currlane>=3; currlane++){
                if(o[currpos+1]!=currlane){
                    curr[currlane]=next[currlane];
                }
                else{
                    int ans=1e8;
                    for(int i=1; i<=3; i++){
                        if(currlane!=i and o[currpos]!=i){
                            ans=min(ans, 1+next[i]); //this is the most imp. step. understand why we did +1 here
                        }
                    }
                    curr[currlane]=ans;
                }
            }
            next=curr; //no need to update curr, v. simple
        }
        return min(next[2], min(1+next[1], 1+next[3]));
    } //TC: O(N)
    public:
    int minSideJumps(vector<int>& obstacles){
        int n=obstacles.size();
        //return solvebyrec(obstacles, n-1, 0, 2);

        // vector<vector<int>> dp(4, vector<int>(n, -1));
        // return solvebymem(obstacles, n-1, 0, 2, dp);

        //return solvebytab(obstacles, n);

        return solvebySO(obstacles, n);
    }
}; //accepted. Same solution was provided in video
int main(){
    return 0;
}












class Solution {
    private:
    int solverec(vector<int>& obstacles, int n, int point, int lane){
        if(point == n) return 0;
        int ans = INT_MAX;
        if(obstacles[point + 1] != lane) ans = min(ans, solverec(obstacles, n, point + 1, lane));
        else{
            for(int curr_lane=1; curr_lane<=3; curr_lane++){
                if(curr_lane != lane and obstacles[point] != curr_lane) ans = min(ans, 1 + solverec(obstacles, n, point, curr_lane));
            }
        }
        return ans;
    }
    int solvemem(vector<int>& obstacles, int n, int point, int lane, vector<vector<int>>& dp){
        if(point == n) return 0;
        if(dp[point][lane] != -1) return dp[point][lane];
        int ans = INT_MAX;
        if(obstacles[point + 1] != lane) ans = min(ans, solvemem(obstacles, n, point + 1, lane, dp));
        else{
            for(int curr_lane=1; curr_lane<=3; curr_lane++){
                if(curr_lane != lane and obstacles[point] != curr_lane) ans = min(ans, 1 + solvemem(obstacles, n, point, curr_lane, dp));
            }
        }
        dp[point][lane] = ans;
        return dp[point][lane];
    }
    public:
    int minSideJumps(vector<int>& obstacles) {
        int n = obstacles.size() - 1;
        // return solverec(obstacles, n, 0, 2);
        vector<vector<int>> dp(n+1, vector<int>(4, -1));
        return solvemem(obstacles, n, 0, 2, dp);
    }
}; //ans written by ma and accepted.