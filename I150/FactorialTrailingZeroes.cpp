#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/factorial-trailing-zeroes/description/?envType=study-plan-v2&envId=top-interview-150
//Code written by me & accepted. Better than 2%:
class Solution {
private:
    int solve(int num, int x, vector<int>& v){
        if(num % x != 0) return 0;
        if(v[num] != -1) return v[num];
        int ans = 1 + solve(num / x, x, v);
        return v[num] = ans;
    }
public:
    int trailingZeroes(int n) {
        int a = 0, b = 0;
        vector<int> v1(n + 1, -1);
        for(int i=2; i<=n; i++) a += solve(i, 2, v1);
        vector<int> v2(n + 1, -1);
        for(int i=5; i<=n; i++) b += solve(i, 5, v2);
        return min(a, b);
    }
};

//Better approach: No need to count power of 2, as it is always greater than power of 5:
class Solution {
private:
    int solve(int num, int x, vector<int>& v){
        if(num % x != 0) return 0;
        if(v[num] != -1) return v[num];
        int ans = 1 + solve(num / x, x, v);
        return v[num] = ans;
    }
public:
    int trailingZeroes(int n) {
        int ans = 0;
        vector<int> v(n + 1, -1);
        for(int i=5; i<=n; i++) ans += solve(i, 5, v);
        return ans;
    }
}; //Written by me & accepted. TC: O(nlogn), SC: O(n). Faster than 3% of submissions.

//Best solution:
class Solution {
public:
    int trailingZeroes(int n) {
        int ans = 0, i = 5;
        while(i <= n){
            ans += (n / i);
            i *= 5;
        }
        return ans;
    }
}; //Written by me & accepted. TC: O(logn), SC: O(1). Faster than 100% of submissions.

int main(){
    return 0;
}