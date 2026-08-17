#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/minimum-swaps-to-make-sequences-increasing/
class Solution {
    private:
    bool istrue(vector<int>& nums1, vector<int>& nums2, int n){
        for(int i=0; i<n-1; i++){
            if(nums1[i] >= nums1[i+1]) return false;
        }
        for(int i=0; i<n-1; i++){
            if(nums2[i] >= nums2[i+1]) return false;
        }
        return true;
    }
    int solverec(vector<int> nums1, vector<int> nums2, int n, int index){
        if(istrue(nums1, nums2, n)) return 0;
        if(index == n) return 1000000;
        int swap=0, notswap=0, temp=nums1[index];
        notswap = solverec(nums1, nums2, n, index+1);
        nums1[index]=nums2[index];
        nums2[index]=temp;
        swap = 1 + solverec(nums1, nums2, n, index+1);
        return min(swap, notswap);
    }
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n=nums1.size();
        return solverec(nums1, nums2, n, 0);
    }
}; //code written by me, logically correct, but gave MLE!

class Solution {
    private:
    bool istrue(vector<int>& nums1, vector<int>& nums2, int n){
        for(int i=0; i<n-1; i++){
            if(nums1[i] >= nums1[i+1]) return false;
        }
        for(int i=0; i<n-1; i++){
            if(nums2[i] >= nums2[i+1]) return false;
        }
        return true;
    }
    int solverec(vector<int> nums1, vector<int> nums2, int n, int index){
        if(istrue(nums1, nums2, n)) return 0;
        if(index == n) return 1000000;
        int swap=INT_MAX, notswap=INT_MAX, temp=nums1[index];
        if((nums1[index] > nums1[index-1]) and (nums2[index] > nums2[index-1]))
            notswap = solverec(nums1, nums2, n, index+1);
        else{
            nums1[index]=nums2[index];
            nums2[index]=temp;
            swap = 1 + solverec(nums1, nums2, n, index+1);
        }
        return min(swap, notswap);
    }
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n=nums1.size();
        vector<int> nums11, nums22;
        nums11.push_back(-1);
        nums22.push_back(-1);
        for(int i=0; i<n; i++){
            nums11.push_back(nums1[i]);
            nums22.push_back(nums2[i]);
        }
        return solverec(nums11, nums22, n+1, 1);
    }
}; //around 80 testcases got passed

class Solution {
    private:
    int solverec(vector<int>& nums1, vector<int>& nums2, int n, int index, int prev1, int prev2){
        if(index == n) return 0;
        int swap1 = INT_MAX, swap2 = INT_MAX, notswap = INT_MAX, temp = 0;
        if((nums1[index] > prev1) and (nums2[index] > prev2)){
            prev1 = nums1[index];
            prev2 = nums2[index];
            notswap = solverec(nums1, nums2, n, index+1, prev1, prev2);
        }
        else{
            temp = prev1;
            prev1 = prev2;
            prev2 = temp;
            if((nums1[index] > prev1) and (nums2[index] > prev2))
                swap1 = 1 + solverec(nums1, nums2, n, index+1, prev1, prev2);
            prev1 = nums2[index];
            prev2 = nums1[index];
            if((nums1[index] > prev1) and (nums2[index] > prev2))
                swap2 = 1 + solverec(nums1, nums2, n, index+1, prev1, prev2);
        }
        return min(swap1, min(swap2, notswap));
    }
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int ans = solverec(nums1, nums2, n, 0, -1, -1);
        return ans;
    }
}; //around 80 testcases got passed

class Solution {
public:
    int solverec(int i,int swappedBefore, vector<int> &nums1,vector<int> &nums2,vector<vector<int>> &dp){
        if(i>=nums1.size()) return 0;
        if(dp[i][swappedBefore]!=-1) return dp[i][swappedBefore];
        int prev1 = nums1[i-1];
        int prev2 = nums2[i-1];
        if(swappedBefore) swap(prev1,prev2);

        int ans = 1e9;  
        if(nums1[i]>prev1 && nums2[i]>prev2) ans = solverec(i+1,0,nums1,nums2,dp);
        if(nums1[i]>prev2 && nums2[i]>prev1) ans = min(ans, 1+solverec(i+1,1,nums1,nums2,dp) );
        return dp[i][swappedBefore] = ans;
    }
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n=nums1.size();
        nums1.insert(nums1.begin(),-1);
        nums2.insert(nums2.begin(),-1);
        vector<vector<int>> dp(n+1,vector<int>(2,-1));
        return solverec(1,0, nums1,nums2,dp);
    }
}; //accepted. Solution given on leetcode
int main(){
    return 0;
}


class Solution{
    private:
    int solverec(vector<int>& nums1, vector<int>& nums2, int n, int index, int prev1, int prev2){
        if(index >= n) return 0;
        int swap = INT_MAX, noswap = INT_MAX;
        if(nums1[index] > prev1 and nums2[index] > prev2){
            noswap = solverec(nums1, nums2, n, index+1, nums1[index], nums2[index]);
            if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solverec(nums1, nums2, n, index+1, nums2[index], nums1[index]);
        }
        else swap = 1 + solverec(nums1, nums2, n, index+1, nums2[index], nums1[index]);
        return min(swap, noswap);
    }
    int solvemem(vector<int>& nums1, vector<int>& nums2, int n, int index, int prev1, int prev2, map<vector<int>, int>& dp){
        if(index >= n) return 0;
        if(dp[{index, prev1, prev2}] != 0) return dp[{index, prev1, prev2}];
        int swap = INT_MAX, noswap = INT_MAX;
        if(nums1[index] > prev1 and nums2[index] > prev2){
            noswap = solvemem(nums1, nums2, n, index+1, nums1[index], nums2[index], dp);
            if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solvemem(nums1, nums2, n, index+1, nums2[index], nums1[index], dp);
        }
        else swap = 1 + solvemem(nums1, nums2, n, index+1, nums2[index], nums1[index], dp);
        dp[{index, prev1, prev2}] = min(swap, noswap);
        return dp[{index, prev1, prev2}];
    }
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2){
        int n = nums1.size();
        // return solverec(nums1, nums2, n, 0, -1, -1);
        map<vector<int>, int> dp;
        return solvemem(nums1, nums2, n, 0, -1, -1, dp);
    }
}; //Brute force code written by me, but gave TLE still after memorization!

class Solution{
    private:
    int solverec(vector<int>& nums1, vector<int>& nums2, int n, int index, bool is_swapped){
        if(index >= n) return 0;
        int swap = INT_MAX, noswap = INT_MAX, prev1, prev2;
        if(index == 0){
            noswap = solverec(nums1, nums2, n, index+1, false);
            swap = 1 + solverec(nums1, nums2, n, index+1, true);
        }
        else{
            if(is_swapped){
                prev1 = nums2[index - 1]; prev2 = nums1[index - 1];
                if(nums1[index] > prev1 and nums2[index] > prev2){
                    noswap = solverec(nums1, nums2, n, index+1, false);
                    if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solverec(nums1, nums2, n, index+1, true);
                }
                else swap = 1 + solverec(nums1, nums2, n, index+1, true);
            }
            else{
                prev1 = nums1[index - 1]; prev2 = nums2[index - 1];
                if(nums1[index] > prev1 and nums2[index] > prev2){
                    noswap = solverec(nums1, nums2, n, index+1, false);
                    if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solverec(nums1, nums2, n, index+1, true);
                }
                else swap = 1 + solverec(nums1, nums2, n, index+1, true);
            }
        }
        return min(swap, noswap);
    }
    int solvemem(vector<int>& nums1, vector<int>& nums2, int n, int index, bool is_swapped, vector<vector<int>>& dp){
        if(index >= n) return 0;
        if(dp[index][is_swapped] != -1) return dp[index][is_swapped];
        int swap = INT_MAX, noswap = INT_MAX, prev1, prev2;
        if(index == 0){
            noswap = solvemem(nums1, nums2, n, index+1, false, dp);
            swap = 1 + solvemem(nums1, nums2, n, index+1, true, dp);
        }
        else{
            if(is_swapped){
                prev1 = nums2[index - 1]; prev2 = nums1[index - 1];
                if(nums1[index] > prev1 and nums2[index] > prev2){
                    noswap = solvemem(nums1, nums2, n, index+1, false, dp);
                    if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solvemem(nums1, nums2, n, index+1, true, dp);
                }
                else swap = 1 + solvemem(nums1, nums2, n, index+1, true, dp);
            }
            else{
                prev1 = nums1[index - 1]; prev2 = nums2[index - 1];
                if(nums1[index] > prev1 and nums2[index] > prev2){
                    noswap = solvemem(nums1, nums2, n, index+1, false, dp);
                    if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solvemem(nums1, nums2, n, index+1, true, dp);
                }
                else swap = 1 + solvemem(nums1, nums2, n, index+1, true, dp);
            }
        }
        dp[index][is_swapped] = min(swap, noswap);
        return dp[index][is_swapped];
    }
    // int solvetab(vector<int>& nums1, vector<int>& nums2, int n){
    //     vector<vector<int>> dp(n+1, vector<int>(2, 0));
    //     for(int s=0; s<=1; s++){
    //         for(int index=n-1; index>=0; index--){
    //             int swap = INT_MAX, noswap = INT_MAX, prev1, prev2;
    //             if(index == 0){
    //                 noswap = dp[index + 1][0];
    //                 swap = 1 + dp[index + 1][1];
    //             }
    //             else{
    //                 if(s == 1){
    //                     prev1 = nums2[index - 1]; prev2 = nums1[index - 1];
    //                     if(nums1[index] > prev1 and nums2[index] > prev2){
    //                         noswap = dp[index + 1][0];
    //                         if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + dp[index + 1][1];
    //                     }
    //                     else swap = 1 + dp[index + 1][1];
    //                 }
    //                 else{
    //                     prev1 = nums1[index - 1]; prev2 = nums2[index - 1];
    //                     if(nums1[index] > prev1 and nums2[index] > prev2){
    //                         noswap = dp[index + 1][0];
    //                         if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + dp[index + 1][1];
    //                     }
    //                     else swap = 1 + dp[index + 1][1];
    //                 }
    //             }
    //             dp[index][s] = min(swap, noswap);
    //         }
    //     }
    //     return min(dp[0][0], dp[0][1]);
    // }
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2){
        int n = nums1.size();
        // return solverec(nums1, nums2, n, 0, 0);
        vector<vector<int>> dp(n, vector<int>(2, -1));
        return solvemem(nums1, nums2, n, 0, 0, dp);
        // return solvetab(nums1, nums2, n);
    }
}; //soln. written by me and accepted on leetcode.


//Solution given in video(best approach):
class Solution{
    private:
    int solverec(vector<int>& nums1, vector<int>& nums2, int n, int index, bool swapped){
        if(index >= n) return 0;
        int prev1 = nums1[index - 1], prev2 = nums2[index - 1];
        if(swapped) swap(prev1, prev2);
        int swap = INT_MAX, noswap = INT_MAX;
        if(nums1[index] > prev1 and nums2[index] > prev2) noswap = solverec(nums1, nums2, n, index+1, 0);
        if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solverec(nums1, nums2, n, index+1, 1);
        return min(swap, noswap);
    }
    int solvemem(vector<int>& nums1, vector<int>& nums2, int n, int index, bool swapped, vector<vector<int>>& dp){
        if(index >= n) return 0;
        if(dp[index][swapped] != -1) return dp[index][swapped];
        int prev1 = nums1[index - 1], prev2 = nums2[index - 1];
        if(swapped) swap(prev1, prev2);
        int swap = INT_MAX, noswap = INT_MAX;
        if(nums1[index] > prev1 and nums2[index] > prev2) noswap = solvemem(nums1, nums2, n, index+1, 0, dp);
        if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + solvemem(nums1, nums2, n, index+1, 1, dp);
        return dp[index][swapped] = min(swap, noswap);
    }
    int solvetab(vector<int>& nums1, vector<int>& nums2, int n){
        vector<vector<int>> dp(n+1, vector<int>(2, 0));
        for(int index = n-1; index >= 1; index--){
            for(int swapped = 1; swapped >= 0; swapped--){
                int prev1 = nums1[index - 1], prev2 = nums2[index - 1];
                if(swapped) swap(prev1, prev2);
                int swap = INT_MAX, noswap = INT_MAX;
                if(nums1[index] > prev1 and nums2[index] > prev2) noswap = dp[index+1][0];
                if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + dp[index+1][1];
                dp[index][swapped] = min(swap, noswap);
            }
        }
        return min(dp[1][0], dp[1][1]);
    }
    int solveso(vector<int>& nums1, vector<int>& nums2, int n){
        int next_swap = 0, next_noswap = 0;
        for(int index = n-1; index >= 1; index--){
            int this_swap, this_noswap;
            for(int swapped = 1; swapped >= 0; swapped--){
                int prev1 = nums1[index - 1], prev2 = nums2[index - 1];
                if(swapped) swap(prev1, prev2);
                int swap = INT_MAX, noswap = INT_MAX;
                if(nums1[index] > prev1 and nums2[index] > prev2) noswap = next_noswap;
                if(nums1[index] > prev2 and nums2[index] > prev1) swap = 1 + next_swap;
                if(swapped) this_swap = min(swap, noswap);
                else this_noswap = min(swap, noswap);
            }
            next_noswap = this_noswap;
            next_swap = this_swap;
        }
        return min(next_noswap, next_swap);
    }
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2){
        int n = nums1.size();
        nums1.insert(nums1.begin(), -1);
        nums2.insert(nums2.begin(), -1);
        // return solverec(nums1, nums2, n+1, 1, 0);
        // vector<vector<int>> dp(n+1, vector<int>(2, -1));
        // return solvemem(nums1, nums2, n+1, 1, 0, dp);
        // return solvetab(nums1, nums2, n+1);
        return solveso(nums1, nums2, n+1);
    }
};