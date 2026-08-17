#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/single-number-ii/description/
//approach 1: Brute-Force

//approach 2:
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        for(int i=0; i<32; i++){
            int count = 0;
            for(int j=0; j<n; j++){
                if((nums[j] & (1 << i)) != 0) count++;
            }
            if(count % 3 != 0) ans += (1 << i);
        }
        return ans;
    }
}; //TC: O(N*32) and SC: O(1)
//or below one (same logic, but some extra space is used)
class Solution{
public:
    int singleNumber(vector<int>& nums){
        int n=nums.size();
        int counter[32]={0};
        for(int i=0; i<n; i++){
            int index=0;
            while((nums[i] != 0) and (index<32)){
                int bit_value=nums[i] & 1;
                if(bit_value == 1){
                    counter[index]+=1;
                }
                nums[i]=nums[i]>>1;
                index+=1;
            }
        }
        long long ans=0;
        for(int i=0; i<32; i++){
            counter[i]=counter[i]%3;
            ans+=counter[i] * pow(2,i);
        }
        return ans;
    }
};

//approach 3: Better than above solution
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size();
        if(n == 1) return nums[0];
        sort(nums.begin(), nums.end());
        for(int i=1; i<n-1; i++){
            if(nums[i] != nums[i-1] and nums[i] != nums[i+1]) return nums[i];
        }
        if(nums[0] != nums[1]) return nums[0];
        return nums[n-1];
    }
}; //TC: O(NlogN) + O(N) and SC: O(1)

//approach 4: Better than above solutions
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size();
        if(n == 1) return nums[0];
        sort(nums.begin(), nums.end());
        for(int i=1; i<n; i+=3){
            if(nums[i] == nums[i+1] and nums[i] != nums[i-1]) return nums[i-1];
        }
        return nums[n-1];
    }
}; //TC: O(NlogN) + O(N/3) and SC: O(1)

//approach 5: Bucket approach(Most Optimal): Muse see video again to understand the concept
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size(), ones = 0, twos = 0;
        for(int i=0; i<n; i++){
            ones = (ones ^ nums[i]) & ~twos;
            twos = (twos ^ nums[i]) & ~ones;
        }
        return ones;
    }
}; //TC: O(N) and SC: O(1)

int main(){
    return 0;
}