#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/submissions/1366316835/
class Solution {
    private:
    int solverec(vector<int>& prices, int n, int fee, int index, bool buyed){
        if(index >= n) return 0;
        int profit = 0;
        if(!buyed){
            int notbuy = solverec(prices, n, fee, index+1, 0);
            int buy = solverec(prices, n, fee, index+1, 1) - fee - prices[index];
            profit = max(profit, max(buy, notbuy));
        }
        else{
            int notsell = solverec(prices, n, fee, index+1, 1);
            int sell = prices[index] + solverec(prices, n, fee, index+1, 0);
            profit = max(profit, max(sell, notsell));
        }
        return profit;
    }
    int solvemem(vector<int>& prices, int n, int fee, int index, bool buyed, vector<vector<int>>& dp){
        if(index >= n) return 0;
        if(dp[index][buyed] != -1) return dp[index][buyed];
        int profit = 0;
        if(!buyed){
            int notbuy = solvemem(prices, n, fee, index+1, 0, dp);
            int buy = solvemem(prices, n, fee, index+1, 1, dp) - fee - prices[index];
            profit = max(profit, max(buy, notbuy));
        }
        else{
            int notsell = solvemem(prices, n, fee, index+1, 1, dp);
            int sell = prices[index] + solvemem(prices, n, fee, index+1, 0, dp);
            profit = max(profit, max(sell, notsell));
        }
        return dp[index][buyed] = profit;
    }
    int solvetab(vector<int>& prices, int n, int fee){
        vector<vector<int>> dp(n+1, vector<int>(2, 0));
        for(int index=n-1; index>=0; index--){
            for(int buyed=1; buyed>=0; buyed--){
                int profit = 0;
                if(!buyed){
                    int notbuy = dp[index+1][0];
                    int buy = dp[index+1][1] - fee - prices[index];
                    profit = max(profit, max(buy, notbuy));
                }
                else{
                    int notsell = dp[index+1][1];
                    int sell = prices[index] + dp[index+1][0];
                    profit = max(profit, max(sell, notsell));
                }
                dp[index][buyed] = profit;
            }
        }
        return dp[0][0];
    }
    int solveso(vector<int>& prices, int n, int fee){
        int currbuy, currsell, nextbuy = 0, nextsell = 0;
        for(int index=n-1; index>=0; index--){
            for(int buyed=1; buyed>=0; buyed--){
                int profit = 0;
                if(!buyed){
                    int notbuy = nextbuy;
                    int buy = nextsell - fee - prices[index];
                    profit = max(profit, max(buy, notbuy));
                }
                else{
                    int notsell = nextsell;
                    int sell = prices[index] + nextbuy;
                    profit = max(profit, max(sell, notsell));
                }
                if(buyed) currsell = profit;
                else currbuy = profit;
            }
            nextbuy = currbuy;
            nextsell = currsell;
        }
        return nextbuy;
    }
    public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        // return solverec(prices, n, fee, 0, 0);
        // vector<vector<int>> dp(n, vector<int>(2, -1));
        // return solvemem(prices, n, fee, 0, 0, dp);
        // return solvetab(prices, n, fee);
        return solveso(prices, n, fee);
    }
}; //Better than 93% TC & 84% SC.

int main(){
    return 0;
}