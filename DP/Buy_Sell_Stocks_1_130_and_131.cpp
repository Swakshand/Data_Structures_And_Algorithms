#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/best-time-to-buy-and-sell-stock/description/
//Iterative solution:
class Solution {
    public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        int low = prices[0], profit = 0;
        for(int i=1; i<n; i++){
            if(prices[i] < low) low = prices[i];
            else profit = max(profit, prices[i] - low);
        }
        return profit;
    }
};

//https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/description/ 
class Solution{
    public:
    int maxProfit(vector<int>& prices){
        int n = prices.size(), low = prices[0], profit = 0;
        for(int i=1; i<n; i++){
            if(prices[i] < low) low = prices[i];
            else{
                profit += (prices[i] - low);
                low = prices[i];
            }
        }
        return profit;
    }
};

//solving using DP:
class Solution{
    private:
    int solverec(vector<int>& prices, int n, int index, bool buyed){
        if(index >= n) return 0;
        int profit = 0;
        if(!buyed and index <= n-2){
            int notbuy = solverec(prices, n, index+1, 0);
            int buy = solverec(prices, n, index+1, 1) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else if(buyed and index >= 1){
            int notsell = solverec(prices, n, index+1, 1);
            int sell = prices[index] + solverec(prices, n, index+1, 0);
            profit = max(profit, max(notsell, sell));
        }
        return profit;
    } //TC: O(2^N)
    int solvemem(vector<int>& prices, int n, int index, bool buyed, vector<vector<int>>& dp){
        if(index >= n) return 0;
        if(dp[index][buyed] != -1) return dp[index][buyed];
        int profit = 0;
        if(!buyed and index <= n-2){
            int notbuy = solvemem(prices, n, index+1, 0, dp);
            int buy = solvemem(prices, n, index+1, 1, dp) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else if(buyed and index >= 1){
            int notsell = solvemem(prices, n, index+1, 1, dp);
            int sell = prices[index] + solvemem(prices, n, index+1, 0, dp);
            profit = max(profit, max(notsell, sell));
        }
        return dp[index][buyed] = profit;
    } //TC: O(2^N)
    int solvetab(vector<int>& prices, int n){
        vector<vector<int>> dp(n+1, vector<int>(2, 0));
        for(int index=n-1; index>=0; index--){
            for(int buyed=1; buyed>=0; buyed--){
                int profit = 0;
                if(!buyed and index <= n-2){
                    int notbuy = dp[index+1][0];
                    int buy = dp[index+1][1] - prices[index];
                    profit = max(profit, max(notbuy, buy));
                }
                else if(buyed and index >= 1){
                    int notsell = dp[index+1][1];
                    int sell = prices[index] + dp[index+1][0];
                    profit = max(profit, max(notsell, sell));
                }
                dp[index][buyed] = profit;
            }
        }
        return dp[0][0];
    } //TC:O(N)
    int solveso(vector<int>& prices, int n){
        int currbuy, currsell, nextbuy = 0, nextsell = 0;
        for(int index=n-1; index>=0; index--){
            for(int buyed=1; buyed>=0; buyed--){
                int profit = 0;
                if(!buyed and index <= n-2){
                    int notbuy = nextbuy;
                    int buy = nextsell - prices[index];
                    profit = max(profit, max(notbuy, buy));
                }
                else if(buyed and index >= 1){
                    int notsell = nextsell;
                    int sell = prices[index] + nextbuy;
                    profit = max(profit, max(notsell, sell));
                }
                if(buyed) currsell = profit;
                else currbuy = profit;
            }
            nextsell = currsell;
            nextbuy = currbuy;
        }
        return nextbuy;
    }
    public:
    int maxProfit(vector<int>& prices){
        int n = prices.size();
        // return solverec(prices, n, 0, 0);
        // vector<vector<int>> dp(n, vector<int>(2, -1));
        // return solvemem(prices, n, 0, 0, dp);
        // return solvetab(prices, n);
        return solveso(prices, n);
    }
};

int main(){
    return 0;
}