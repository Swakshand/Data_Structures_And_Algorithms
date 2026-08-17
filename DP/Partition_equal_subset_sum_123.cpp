#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/subset-sum-problem2014/1
class Solution{
    private:
    bool solvebyrec(vector<int> &v, int target){
        if(target==0) return true;
        if(target < 0) return false;
        int size = v.size();
        bool ans = false;
        for(int i=0; i<size; i++){
            int num = v[i];
            v.erase(v.begin() + i);
            ans = ans or solvebyrec(v, target-v[i]);
            if(ans) return ans;
            v.insert(v.begin() + i, num);
        }
        return false;
    }
    bool solvebymem(vector<int> &v, int target, vector<int> &dp){
        if(target==0) return true;
        if(target < 0) return false;
        if(dp[target] != -1) return dp[target];
        int size = v.size();
        bool ans = false;
        for(int i=0; i<size; i++){
            int num = v[i];
            v.erase(v.begin() + i);
            ans = ans or solvebymem(v, target-num, dp);
            if(ans){
                dp[target]=true;
                return dp[target];
            }
            v.insert(v.begin() + i, num);
        }
        dp[target]=false;
        return dp[target];
    }
    public:
    int equalPartition(int N, int arr[]){
        vector<int> v;
        int sum = 0;
        for(int i=0; i<N; i++){
            v.push_back(arr[i]);
            sum+=arr[i];
        }
        sort(v.begin(), v.end());
        if(sum%2 == 1) return 0;
        int target = sum/2;
        
        //bool ans = solvebyrec(v,target);
        vector<int> dp(sum+1, -1);
        bool ans = solvebymem(v,target,dp);
        if(ans) return 1;
        return 0;
    }
}; //written by me and accepted on GFG

class Solution{
    private:
    bool solvebyrec(int arr[], int target, int N, int sum, int index){
        if(index >= N) return false;
        if(sum == target) return true;
        if(sum > target) return false;
        bool include = solvebyrec(arr, target, N, sum+arr[index], index+1);
        bool exclude = solvebyrec(arr, target, N, sum, index+1);
        bool ans = include or exclude;
        return ans;
    }
    bool solvebymem(int arr[], int target, int N, int sum, int index, vector<vector<int>> &dp){
        if(index >= N) return false;
        if(sum == target) return true;
        if(sum > target) return false;
        if(dp[index][sum] != -1) return dp[index][sum];
        bool include = solvebymem(arr, target, N, sum+arr[index], index+1, dp);
        bool exclude = solvebymem(arr, target, N, sum, index+1, dp);
        bool ans = include or exclude;
        dp[index][sum]=ans;
        return dp[index][sum];
    }
    bool solvebytab(int arr[], int target, int N){
        vector<vector<int>> dp(N, vector<int>(target+1, -1));
        for(int i=0; i<N; i++) dp[i][target]=1;
        for(int index=N-1; index>=0; index--){
            for(int sum=target-1; sum>=0; sum--){
                bool ans, include, exclude = false;
                if(((index+1 >= 0) and (index+1 < N)) and ((sum+arr[index] >= 0) and (sum+arr[index] <= target)))
                    include = dp[index+1][sum+arr[index]];
                if(((index+1 >= 0) and (index+1 < N)) and ((sum >= 0) and (sum <= target)))
                    exclude = dp[index+1][sum];
                ans = include or exclude;
                dp[index][sum]=ans;
            }
        }
        return dp[0][0];
    }
    bool solvebyso(int arr[], int target, int N){
        vector<int> curr(target+1, 1);
        vector<int> prev(target+1, 1);
        // for(int i=0; i<N; i++) dp[i][target]=1;
        for(int index=N-1; index>=0; index--){
            for(int sum=target-1; sum>=0; sum--){
                bool ans, include, exclude = false;
                if(((index+1 >= 0) and (index+1 < N)) and ((sum+arr[index] >= 0) and (sum+arr[index] <= target)))
                    include = prev[sum+arr[index]];
                if(((index+1 >= 0) and (index+1 < N)) and ((sum >= 0) and (sum <= target)))
                    exclude = prev[sum];
                ans = include or exclude;
                curr[sum]=ans;
            }
            prev=curr;
        }
        return prev[0];
    }
    public:
    int equalPartition(int N, int arr[]){
        int sum=0;
        for(int i=0; i<N; i++) sum+=arr[i];
        if(sum%2 == 1) return 0;
        int target=sum/2;
        
        // bool ans = solvebyrec(arr, target, N, 0, 0);
        
        // vector<vector<int>> dp(N, vector<int>(target+1, -1));
        // bool ans = solvebymem(arr, target, N, 0, 0, dp);
        
        // bool ans = solvebytab(arr, target, N);
        
        bool ans = solvebyso(arr, target, N);
        if(ans) return 1;
        return 0;
    }
}; //best approach of pick and not pick as explained in video

int main(){
    return 0;
}





class Solution{
    private:
    bool solverec1(int arr[], int n, int index, int first, int second){
        if(index == n and first == second) return 1;
        if(index == n and first != second) return 0;
        bool ans1 = solverec1(arr, n, index+1, first + arr[index], second);
        bool ans2 = solverec1(arr, n, index+1, first, second + arr[index]);
        return (ans1 or ans2);
    }
    int solverec2(int arr[], int n, int total_sum, int index, int sum){
        if(index == n and sum == total_sum/2) return 1;
        if(index == n and sum != total_sum/2) return 0;
        bool include = solverec2(arr, n, total_sum, index+1, sum + arr[index]);
        bool exclude = solverec2(arr, n, total_sum, index+1, sum);
        return (include or exclude);
    }
    int solvemem(int arr[], int n, int target, int index, int sum, vector<vector<int>>& dp){
        if(sum == target) return true;
        if(index >= n or sum > target) return false;
        if(dp[index][sum] != -1) return dp[index][sum];
        bool include = solvemem(arr, n, target, index+1, sum + arr[index], dp);
        bool exclude = solvemem(arr, n, target, index+1, sum, dp);
        dp[index][sum] = (include or exclude);
        return dp[index][sum];
    }
    bool solvebytab(int arr[], int target, int N){
        vector<vector<int>> dp(N, vector<int>(target+1, -1));
        for(int i=0; i<N; i++) dp[i][target]=1;
        for(int index=N-1; index>=0; index--){
            for(int sum=target-1; sum>=0; sum--){
                bool ans, include, exclude = false;
                if(((index+1 >= 0) and (index+1 < N)) and ((sum+arr[index] >= 0) and (sum+arr[index] <= target)))
                    include = dp[index+1][sum+arr[index]];
                if(((index+1 >= 0) and (index+1 < N)) and ((sum >= 0) and (sum <= target)))
                    exclude = dp[index+1][sum];
                ans = include or exclude;
                dp[index][sum]=ans;
            }
        }
        return dp[0][0];
    }
    public:
    int equalPartition(int N, int arr[]){
        // return solverec1(arr, N, 0, 0, 0);
        int sum = 0;
        for(int i=0; i<N; i++) sum += arr[i];
        if(sum%2 == 1) return 0;
        // return solverec2(arr, N, sum, 0, 0);
        // vector<vector<int>> dp(N, vector<int>(sum+1, -1));
        // return solvemem(arr, N, sum/2, 0, 0, dp);
        return solvebytab(arr, N, sum/2);
    }
}; //best possible solution written by me.