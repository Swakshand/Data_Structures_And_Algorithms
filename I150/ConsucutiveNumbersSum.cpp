#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/consecutive-numbers-sum/description/
//Code writen by me & accepted:
class Solution {
public:
    int consecutiveNumbersSum(int n) {
        int ans = 1;
        if(n % 2 == 1){
            for(int i=3; (n / i > i / 2); i+=2){
                if(n % i == 0) ans++;
            }
            for(int i=2; (n / i >= i / 2); i+=4){
                if(n % i == i / 2) ans++;
            }
        }
        else{
            for(int i=3; (n / i > i / 2); i+=2){
                if(n % i == 0) ans++;
            }
            for(int i=4; (n / i >= i / 2); i+=4){
                if(n % i == i / 2) ans++;
            }
        }
        return ans;
    }
}; //TC: O(sqrt(n)), SC: O(1). Faster than 100% of submissions.

//best mathematical solution:
class Solution {
public:
    int consecutiveNumbersSum(int n) {
        int ans = 0;
        for (int k = 1; k*(k-1)/2<n; ++k) {
            if ((n-k*(k-1)/2)%k == 0) {
                ++ans;
            }
        }
        return ans;
    }
}; //must go through the mathematical derivation to understand this solution: https://leetcode.com/problems/consecutive-numbers-sum/solutions/5384977/full-math-solution-simple-proof/

int main(){
    return 0;
}