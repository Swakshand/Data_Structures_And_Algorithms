#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/powx-n/description/?envType=study-plan-v2&envId=top-interview-150
//Code written by me & accepted. TC: O(logn), SC: O(1). Faster than 100% of submissions.
class Solution {
public:
    double myPow(double x, int n) {
        if(n == -2147483648){
            x = 1 / (x * x);
            n = 1073741824;
        }
        else if(n < 0){
            x = 1 / x;
            n *= -1;
        }
        double ans = 1;
        while(n > 0){
            if(n % 2 == 1) ans = (ans * x);
            x = (x * x); n /= 2;
        }
        return ans;
    }
};

int main(){
    return 0;
}