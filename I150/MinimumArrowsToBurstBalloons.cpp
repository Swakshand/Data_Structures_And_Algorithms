#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/description/?envType=study-plan-v2&envId=top-interview-150
class Solution {
    private:
    static bool cmp(vector<int>& a, vector<int>& b){
        if(a[1] == b[1]) return (a[0] < b[0]);
        return (a[1] < b[1]);
    }
    public:
    int findMinArrowShots(vector<vector<int>>& points) {
        int n = points.size();
        sort(points.begin(), points.end(), cmp);
        int ans = 1, s = points[0][0], e = points[0][1];
        for(int i=1; i<n; i++){
            if(points[i][0] <= e){
                s = max(s, points[i][0]);
                e = min(e, points[i][1]);
            }
            else{
                ans++;
                s = points[i][0];
                e = points[i][1];
            }
        }
        return ans;
    }
}; //written by me & accepted. TC: O(nlogn), SC: O(1). Faster than 40% of submissions.

//Explore more approaches on LeetCode.
int main(){
    return 0;
}