#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/description/
//approach 1: Brute-Force

//approach 2:
#define ll long long
class Solution {
    private:
    bool solve(vector<int>& v, int n, int m, int k, int days){
        int ans = 0, prev = -1;
        for(int i=0; i<n; i++){
            if(v[i] > days){
                ans += ((i - prev - 1) / k);
                prev = i;
            }
        }
        ans += ((n - prev - 1) / k);
        if(ans < m) return false;
        return true;
    }
    public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        ll M = m, K = k;
        ll phool = M*K;
        if(phool > n) return -1;
        int s = 1, e = *max_element(bloomDay.begin(), bloomDay.end()), ans = -1;
        while(s <= e){
            int mid = (s + e)/2;
            bool isPossible = solve(bloomDay, n, m, k, mid);
            if(isPossible){e = mid - 1; ans = mid;}
            else s = mid + 1;
        }
        return ans;
    }
}; //Better than 99%.

int main(){
    return 0;
}