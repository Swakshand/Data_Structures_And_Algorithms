#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/koko-eating-bananas/description/
//approach 1: Brue-Force: Check for all numbers from 1 to max(piles)

//approach 2: Binary Search:
#define ll long long
class Solution {
    private:
    ll solve(vector<int>& piles, int n, int speed){
        ll ans = 0;
        for(int i=0; i<n; i++){
            ll q = piles[i] / speed, rem = piles[i] % speed;
            if(rem == 0) ans += q;
            else ans += (q + 1);
        }
        return ans;
    }
    public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int n = piles.size();
        ll s = 1, e = *max_element(piles.begin(), piles.end());
        while(s <= e){
            ll mid = s + ((e - s)/2);
            ll time = solve(piles, n, mid);
            if(time <= h) e = mid - 1;
            else s = mid + 1;
        }
        return s;
    }
}; //Better than 100%. TC: O(NLog(Max(Piles))) and SC:O(1).

int main(){
    return 0;
}