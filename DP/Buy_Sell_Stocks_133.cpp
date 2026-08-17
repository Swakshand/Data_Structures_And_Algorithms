#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/description/
class Solution{
    private:
    int solverec(int k, vector<int>& prices, int n, int index, int transactions, bool buyed){
        if(index >= n or (transactions >= k and buyed == 0)) return 0;
        int profit = 0;
        if(!buyed and index <= n-2){
            int notbuy = solverec(k, prices, n, index+1, transactions, 0);
            int buy = solverec(k, prices, n, index+1, transactions+1, 1) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else if(buyed and index >= 1){
            int notsell = solverec(k, prices, n, index+1, transactions, 1);
            int sell = prices[index] + solverec(k, prices, n, index+1, transactions, 0);
            profit = max(profit, max(notsell, sell));
        }
        return profit;
    }
    int solvemem(int k, vector<int>& prices, int n, int index, int transactions, bool buyed, vector<vector<vector<int>>>& dp){
        if(index >= n or (transactions >= k and buyed == 0)) return 0;
        if(dp[index][transactions][buyed] != -1) return dp[index][transactions][buyed];
        int profit = 0;
        if(!buyed and index <= n-2){
            int notbuy = solvemem(k, prices, n, index+1, transactions, 0, dp);
            int buy = solvemem(k, prices, n, index+1, transactions+1, 1, dp) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else if(buyed and index >= 1){
            int notsell = solvemem(k, prices, n, index+1, transactions, 1, dp);
            int sell = prices[index] + solvemem(k, prices, n, index+1, transactions, 0, dp);
            profit = max(profit, max(notsell, sell));
        }
        return dp[index][transactions][buyed] = profit;
    }
    int solvetab(int k, vector<int>& prices, int n){
        vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(k+2, vector<int>(2, 0)));
        for(int index=n-1; index>=0; index--){
            for(int transactions=k; transactions>=0; transactions--){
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
    int solveso(int k, vector<int>& prices, int n){
        vector<vector<int>> next(k+2, vector<int>(2, 0));
        vector<vector<int>> curr(k+2, vector<int>(2, 0));
        for(int index=n-1; index>=0; index--){
            for(int transactions=k; transactions>=0; transactions--){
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
    int maxProfit(int k, vector<int>& prices){
        int n = prices.size();
        // return solverec(k, prices, n, 0, 0, 0);
        // vector<vector<vector<int>>> dp(n, vector<vector<int>>(k+1, vector<int>(2, -1)));
        // return solvemem(k, prices, n, 0, 0, 0, dp);
        // return solvetab(k, prices, n);
        return solveso(k, prices, n);
    }
}; //just copy pasted previous Q code. Better than 57% TC and 80% SC!

//Now, we will solve this question with the help of 'Transaction Number' concept:
class Solution{
    private:
    int solverec(vector<int>& prices, int n, int k, int index, int OperationNumber){
        if(index >= n or OperationNumber >= 2*k) return 0;
        int profit = 0;
        if(OperationNumber%2 == 0){
            int notbuy = solverec(prices, n, k, index+1, OperationNumber);
            int buy = solverec(prices, n, k, index+1, OperationNumber+1) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else{
            int notsell = solverec(prices, n, k, index+1, OperationNumber);
            int sell = prices[index] + solverec(prices, n, k, index+1, OperationNumber+1);
            profit = max(profit, max(notsell, sell));
        }
        return profit;
    }
    int solvemem(vector<int>& prices, int n, int k, int index, int OperationNumber, vector<vector<int>>& dp){
        if(index >= n or OperationNumber >= 2*k) return 0;
        if(dp[index][OperationNumber] != -1) return dp[index][OperationNumber];
        int profit = 0;
        if(OperationNumber%2 == 0){
            int notbuy = solvemem(prices, n, k, index+1, OperationNumber, dp);
            int buy = solvemem(prices, n, k, index+1, OperationNumber+1, dp) - prices[index];
            profit = max(profit, max(notbuy, buy));
        }
        else{
            int notsell = solvemem(prices, n, k, index+1, OperationNumber, dp);
            int sell = prices[index] + solvemem(prices, n, k, index+1, OperationNumber+1, dp);
            profit = max(profit, max(notsell, sell));
        }
        return dp[index][OperationNumber] = profit;
    }
    int solvetab(vector<int>& prices, int n, int k){
        vector<vector<int>> dp(n+1, vector<int>((2*k)+1, 0));
        for(int index=n-1; index>=0; index--){
            for(int OperationNumber=((2*k)-1); OperationNumber>=0; OperationNumber--){
                int profit = 0;
                if(OperationNumber%2 == 0){
                    int notbuy = dp[index+1][OperationNumber];
                    int buy = dp[index+1][OperationNumber+1] - prices[index];
                    profit = max(profit, max(notbuy, buy));
                }
                else{
                    int notsell = dp[index+1][OperationNumber];
                    int sell = prices[index] + dp[index+1][OperationNumber+1];
                    profit = max(profit, max(notsell, sell));
                }
                dp[index][OperationNumber] = profit;
            }
        }
        return dp[0][0];
    }
    int solveso(vector<int>& prices, int n, int k){
        // vector<vector<int>> dp(n+1, vector<int>((2*k)+1, 0));
        vector<int> next((2*k)+1, 0);
        vector<int> curr((2*k)+1, 0);
        for(int index=n-1; index>=0; index--){
            for(int OperationNumber=((2*k)-1); OperationNumber>=0; OperationNumber--){
                int profit = 0;
                if(OperationNumber%2 == 0){
                    int notbuy = next[OperationNumber];
                    int buy = next[OperationNumber+1] - prices[index];
                    profit = max(profit, max(notbuy, buy));
                }
                else{
                    int notsell = next[OperationNumber];
                    int sell = prices[index] + next[OperationNumber+1];
                    profit = max(profit, max(notsell, sell));
                }
                curr[OperationNumber] = profit;
            }
            next = curr;
        }
        return next[0];
    }
    public:
    int maxProfit(int k, vector<int>& prices){
        int n = prices.size();
        // return solverec(prices, n, k, 0, 0);
        // vector<vector<int>> dp(n, vector<int>((2*k)+1, -1));
        // return solvemem(prices, n, k, 0, 0, dp);
        // return solvetab(prices, n, k);
        return solveso(prices, n, k);
    }
}; //better than 89% in TC and 94% in SC!

int main(){
    return 0;
}