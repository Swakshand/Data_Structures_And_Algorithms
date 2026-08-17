#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/minimum-bit-flips-to-convert-number/description/
class Solution {
public:
    int minBitFlips(int start, int goal) {
        int num = start ^ goal;
        int count = 0;
        while(num != 0){
            num = num & (num - 1);
            count++;
        }
        return count;
    }
}; //TC: O(31) in worst case.
//many more approaches are possible.

int main(){
    return 0;
}