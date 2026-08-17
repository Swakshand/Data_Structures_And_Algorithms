#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/subsets/description/
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;
        for(int i=0; i<pow(2, n); i++){
            vector<int> v;
            int index = n - 1, num = i;
            while(num > 0){
                int bit = num & 1;
                num = num >> 1;
                if(bit == 1) v.push_back(nums[index]);
                index--;
            }
            ans.push_back(v);
        }
        return ans;
    }
}; //TC and SC almost: O(2^N) * N

int main(){
    return 0;
}