#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/max-points-on-a-line/description/
//Code written by me & accepted:
class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size(), ans = 1;
        double slope = 0.0;
        unordered_map<double, int> m;
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if(i == j) continue;
                if(points[i][0] != points[j][0]) slope = (double)(points[i][1] - points[j][1]) / (points[i][0] - points[j][0]);
                else slope = INT_MAX;
                m[slope]++;
                ans = max(ans, m[slope] + 1);
            }
            m.clear();
        }
        return ans;
    }
}; //TC: O(n^2), SC: O(n). Faster than 53% of submissions.

//Exact same but a bit optimized solution:
class Solution {
public:
    int maxPoints(vector<vector<int>>& pt) {
        int ans=1; 
        int n=pt.size();
        for(int i=0;i<n-1;i++){ // slope of every point with selected point
            map<double,int> mp;
            for(int j=i+1;j<n;j++){
                double x = (double)(pt[j][1]-pt[i][1])/(double)(pt[j][0]-pt[i][0]); //calculating the slope
                if(pt[j][1]-pt[i][1]<0 &&(pt[j][0]-pt[i][0])==0 ) mp[abs(x)]++; //infinite slop for Perpendicular line
                else mp[x]++; //storing the slop into map
            }
            int temp = 0;
            for(auto it:mp) temp = max(temp, it.second+1); // +1 for the current point(point itself)
            ans = max(temp, ans);
        }
        return ans;
    }
};
int main(){
    return 0;
}