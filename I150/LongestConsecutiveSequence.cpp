#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/longest-consecutive-sequence/description/?envType=study-plan-v2&envId=top-interview-150
//approach 1: Extreme Brute Force: Explained in Striver Video

//approach 2: Sorting the array and then finding the longest consecutive sequence.
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        int n = nums.size(), ans = 1, len = 1;
        if(n == 0) return 0;
        sort(nums.begin(), nums.end());
        for(int i=1; i<n; i++){
            if(nums[i] == nums[i - 1]) continue;
            if(nums[i] == (nums[i - 1] + 1)) len++;
            else{
                ans = max(ans, len);
                len = 1;
            }
        }
        ans = max(ans, len);
        return ans;
    }
};
//TC: O(n log n) and SC: O(1) as we are not using any extra space.

//approach 3: Using a set to store the numbers and then finding the longest consecutive sequence.
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        int n = nums.size(), ans = 1, len = 1;
        if(n == 0) return 0;
        unordered_set<int> s;
        for(int i=0; i<n; i++) s.insert(nums[i]);
        for(auto i : s){
            len = 1;
            if(s.find(i - 1) == s.end()){
                int num = i;
                while(s.find(num + 1) != s.end()){
                    num += 1;
                    len++;
                }
                ans = max(ans, len);
            }
        }
        return ans;
    }
}; //TC: O(n) and SC: O(n) as we are using a set to store the numbers.

int main(){
    return 0;
}