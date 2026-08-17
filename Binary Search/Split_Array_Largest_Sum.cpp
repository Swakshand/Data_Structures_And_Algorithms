#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/split-array-largest-sum/
//approach 1: Brute-Force: The extremely naive approach is to check all possible answers from max(arr[]) to sum(arr[]).
//The minimum value for which we can make k subarrays will be our answer.
//Time Complexity: O(N * (sum(arr[])-max(arr[])+1)), where N = size of the array, sum(arr[]) = sum of all array elements, max(arr[]) = max of all array elements.

//approach 2: Binary Search
class Solution {
    private:
    bool isPossible(vector<int>& nums, int n, int k, int mid){
        int parts = 1, currsum = 0;
        for(int i=0; i<n; i++){
            if(nums[i] > mid) return false;
            currsum += nums[i];
            if(currsum > mid){
                currsum = nums[i];
                parts++;
            }
        }
        if(parts <= k) return true;
        return false;
    }
    public:
    int splitArray(vector<int>& nums, int k) {
        int n = nums.size(), s = 0, e = 0;
        for(int i=0; i<n; i++) e += nums[i];
        int ans = e;
        while(s <= e){
            int mid = (s + e)/2;
            if(isPossible(nums, n, k, mid)){
                ans = mid;
                e = mid - 1;
            }
            else s = mid + 1;
        }
        return ans;
    }
};

int main(){
    return 0;
}