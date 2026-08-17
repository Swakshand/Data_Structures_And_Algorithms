#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/maximum-sum-of-non-adjacent-elements_843261?leftPanelTab=1
//Maximum sum of non-adjacent elements
pair<int, int> solve(vector<int> &nums, int index){
    pair<int, int> ans;
    if(index==0){
        ans=make_pair(nums[0], 0);
        return ans;
    }
    pair<int, int> prev=solve(nums, index-1);
    ans.first=prev.second + nums[index];
    ans.second=max(prev.first, prev.second);
    return ans;
}
int maximumNonAdjacentSum(vector<int> &nums){
    int n=nums.size();
    pair<int, int> ans=solve(nums, n-1);
    return max(ans.first, ans.second);
} //using only recursion, runtime: 99ms, faster than 58%. This runs in O(N)

//solutions that were discussed in the video:
int maxsumbyrec(vector<int> &nums, int index){
    if(index<0) return 0;
    if(index==0) return nums[0];
    int ans1=maxsumbyrec(nums, index-2) + nums[index];
    int ans2=maxsumbyrec(nums, index-1);
    return max(ans1, ans2);
}
int maxsumbymem(vector<int> &nums, int index, vector<int> &dp){
    if(index<0) return 0;
    if(index==0) return nums[0];
    if(dp[index]!=-1) return dp[index];
    int ans1=maxsumbymem(nums, index-2, dp) + nums[index];
    int ans2=maxsumbymem(nums, index-1, dp);
    dp[index]=max(ans1, ans2);
    return dp[index];
}
int maxsumbytab(vector<int> &nums, int n){
    vector<int> dp(n);
    dp[0]=nums[0];
    dp[1]=max(nums[0], nums[1]);
    for(int i=2; i<n; i++){
        int ans1=dp[i-2]+nums[i];
        int ans2=dp[i-1];
        dp[i]=max(ans1, ans2);
    }
    return dp[n-1];
}
int maxsumbyspaceoptimization(vector<int> &nums, int n){
    int prev1=nums[0];
    int prev2=max(nums[0], nums[1]);
    for(int i=2; i<n; i++){
        int ans1=prev1+nums[i];
        int ans2=prev2;
        int curr=max(ans1, ans2);
        prev1=prev2;
        prev2=curr;
    }
    return prev2;
}
int maximumNonAdjacentSum(vector<int> &nums){
    int n=nums.size();
    //vector<int> dp(n, -1);
    //int ans=maxsumbymem(nums, n-1, dp);
    //int ans=maxsumbytab(nums, n);
    int ans=maxsumbyspaceoptimization(nums, n);
    return ans;
}
int main(){
    return 0;
}