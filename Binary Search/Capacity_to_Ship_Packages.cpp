#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/description/
//approach 1: Brute-Force

//approach 2: BS
class Solution {
    private:
    bool isPoss(vector<int>& v, int n, int days, int maxw){
        int d = 0, w = 0;
        for(int i=0; i<n; i++){
            if(v[i] > maxw) return false;
            if((w + v[i]) <= maxw) w += v[i];
            else{
                w = v[i];
                d++;
            }
        }
        d++;
        if(d <= days) return true;
        return false;
    }
    public:
    int shipWithinDays(vector<int>& weights, int days) {
        int n = weights.size();
        int e = 0;
        for(int i=0; i<n; i++) e += weights[i];
        int s = 1, ans = 0;
        while(s <= e){
            int mid = (s + e)/2;
            if(isPoss(weights, n, days, mid)){
                ans = mid;
                e = mid - 1;
            }
            else s = mid + 1;
        }
        return ans;
    }
};

int main(){
    return 0;
}