#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/single-number-iii/description/
//approach 1: Brute-Force(map)
//approach 2: Brute-Force(sorting)

//approach 3: Bucket approach:
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        int n = nums.size();
        int odd_bit = -1;
        vector<int> v1, v2;
        for(int i=0; i<32; i++){
            int count = 0;
            for(int j=0; j<n; j++){
                if((nums[j] & (1 << i)) != 0) count++;
            }
            if(count % 2 == 1){
                odd_bit = i;
                break;
            }
        } //first we find which bit has odd occurances, and then separate the numbers according to that bit.
        for(int i=0; i<n; i++){
            int val = nums[i] & (1 << odd_bit);
            if(val != 0) v1.push_back(nums[i]);
            else v2.push_back(nums[i]);
        }
        int ans1 = 0, ans2 = 0;
        for(auto i : v1) ans1 = ans1 ^ i;
        for(auto i : v2) ans2 = ans2 ^ i;
        return {ans1, ans2};
    }
}; //written by me and accepted. Poor SC and TC.

//approach 4: Modification of above approach
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        int n = nums.size();
        long long Xor = 0;
        for(int i=0; i<n; i++) Xor = Xor ^ nums[i];
        int rightmost_diff_bit = (Xor & (Xor - 1)) ^ Xor;
        int ans1 = 0, ans2 = 0;
        for(int i=0; i<n; i++){
            if((nums[i] & rightmost_diff_bit) == 0) ans1 = ans1 ^ nums[i];
            else ans2 = ans2 ^ nums[i];
        }
        return {ans1, ans2}; 
    }
}; //TC: O(N) and SC: O(1)

//Exactly similar question: https://www.geeksforgeeks.org/problems/two-numbers-with-odd-occurrences5846/1

int main(){
    return 0;
}