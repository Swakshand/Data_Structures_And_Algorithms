#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/divide-two-integers/description/
class Solution {
    private:
    int solverec(int dividend, int divisor){
        if(dividend < divisor) return 0;
        int org_divisor = divisor, i = 0;
        while(dividend >= divisor){
            if(dividend == divisor) return pow(2, i);
            divisor = divisor << 1;
            i++;
        }
        return (pow(2, i-1) + solverec(dividend - (divisor >> 1), org_divisor));
    }
    public:
    int divide(int dividend, int divisor) {
        int ans = solverec(abs(dividend), abs(divisor));
        if((dividend <= 0 and divisor >= 0) or (dividend >= 0 and divisor <= 0)) return -ans;
        return ans;
    }
}; //code written by me and works for all cases except for edge cases, where dividend is INT_MIN or INT_MAX.

//exact same solution explained by striver, just handled edge cases well:
class Solution {
    public:
    int divide (int dividend, int divisor) {
        if(dividend == divisor) return 1;
        bool sign = true;
        if (dividend >= 0 && divisor < 0) sign = false;
        else if (dividend <= 0 && divisor > 0) sign = false;
        long n = abs(dividend);
        long d = abs(divisor);
        divisor = abs(divisor);
        long quotient = 0;
        while(n >= d) {
            int cnt = 0;
            while(n >= (d << (cnt+1))) {
                cnt += 1;
            }
            quotient += (1 << cnt);
            n -= (d << cnt);
        }
        if (quotient == (1<<31) && sign) return INT_MAX;
        if (quotient == (1<<31) && !sign) return INT_MIN;
        return sign ? quotient : -quotient;
    }
};

int main(){
    return 0;
}