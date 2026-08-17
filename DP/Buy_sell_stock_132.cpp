#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/description/
//just copy pasted previous solution:
class Solution{
    private:
    int solverec(vector<int>& prices, int n, int index, int transactions, bool buyed){
        if(index >= n or (transactions >= 2 and buyed == 0)) return 0;
        int profit = 0;
        if(!buyed and index <= n-2){
            int notbuy = solverec(prices, n, index+1, transactions, 0);
            int buy = solverec(prices, n, index+1, transactions+1, 1) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else if(buyed and index >= 1){
            int notsell = solverec(prices, n, index+1, transactions, 1);
            int sell = prices[index] + solverec(prices, n, index+1, transactions, 0);
            profit = max(profit, max(notsell, sell));
        }
        return profit;
    }
    int solvemem(vector<int>& prices, int n, int index, int transactions, bool buyed, vector<vector<vector<int>>>& dp){
        if(index >= n or (transactions >= 2 and buyed == 0)) return 0;
        if(dp[index][transactions][buyed] != -1) return dp[index][transactions][buyed];
        int profit = 0;
        if(!buyed and index <= n-2){
            int notbuy = solvemem(prices, n, index+1, transactions, 0, dp);
            int buy = solvemem(prices, n, index+1, transactions+1, 1, dp) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else if(buyed and index >= 1){
            int notsell = solvemem(prices, n, index+1, transactions, 1, dp);
            int sell = prices[index] + solvemem(prices, n, index+1, transactions, 0, dp);
            profit = max(profit, max(notsell, sell));
        }
        return dp[index][transactions][buyed] = profit;
    }
    int solvetab(vector<int>& prices, int n){
        vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(4, vector<int>(2, 0)));
        for(int index=n-1; index>=0; index--){
            for(int transactions=2; transactions>=0; transactions--){
                for(int buyed=1; buyed>=0; buyed--){
                    int profit = 0;
                    if(!buyed and index <= n-2){
                        int notbuy = dp[index+1][transactions][0];
                        int buy = dp[index+1][transactions+1][1] - prices[index];
                        profit = max(profit, max(notbuy, buy));
                    }
                    else if(buyed and index >= 1){
                        int notsell = dp[index+1][transactions][1];
                        int sell = prices[index] + dp[index+1][transactions][0];
                        profit = max(profit, max(notsell, sell));
                    }
                    dp[index][transactions][buyed] = profit;
                }
            }
        }
        return dp[0][0][0];
    } //TC:O(N)
    int solveso(vector<int>& prices, int n){
        // vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(4, vector<int>(2, 0)));
        vector<vector<int>> next(4, vector<int>(2, 0));
        vector<vector<int>> curr(4, vector<int>(2, 0));
        for(int index=n-1; index>=0; index--){
            for(int transactions=2; transactions>=0; transactions--){
                for(int buyed=1; buyed>=0; buyed--){
                    int profit = 0;
                    if(!buyed and index <= n-2){
                        int notbuy = next[transactions][0];
                        int buy = next[transactions+1][1] - prices[index];
                        profit = max(profit, max(notbuy, buy));
                    }
                    else if(buyed and index >= 1){
                        int notsell = next[transactions][1];
                        int sell = prices[index] + next[transactions][0];
                        profit = max(profit, max(notsell, sell));
                    }
                    curr[transactions][buyed] = profit;
                }
            }
            next = curr;
        }
        return next[0][0];
    }
    public:
    int maxProfit(vector<int>& prices){
        int n = prices.size();
        // return solverec(prices, n, 0, 0, 0);
        // vector<vector<vector<int>>> dp(n, vector<vector<int>>(3, vector<int>(2, -1)));
        // return solvemem(prices, n, 0, 0, 0, dp);
        // return solvetab(prices, n);
        return solveso(prices, n);
    }
}; //3D DP soln. written by me & accepted! Only 5% better TC and SC. Same code was given in video
//SO solution was 70% better!

int main(){
    return 0;
}