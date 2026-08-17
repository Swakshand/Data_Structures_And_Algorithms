#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/insert-interval/description/?envType=study-plan-v2&envId=top-interview-150
//Code written by me & accepted:
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> ans;
        int n = intervals.size(), i = 0;
        if(n == 0) return {newInterval};
        while(i < n and intervals[i][1] < newInterval[0]){
            ans.push_back(intervals[i]);
            i++;
        }
        ans.push_back(newInterval);
        if(i < n and newInterval[1] <= intervals[i][1] and newInterval[1] >= intervals[i][0]){
            ans.back()[0] = min(newInterval[0], intervals[i][0]);
            ans.back()[1] = intervals[i][1];
            i++;
        }
        else if(i < n and newInterval[1] >= intervals[i][1]){
            ans.back()[0] = min(newInterval[0], intervals[i][0]);
            while(i < n and intervals[i][0] <= newInterval[1]){
                ans.back()[1] = max(intervals[i][1], ans.back()[1]);
                i++;
            }
        }
        while(i < n){
            ans.push_back(intervals[i]);
            i++;
        }
        return ans;
    }
};

//more logical code, using mergeintervals function:
class Solution {
private:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<vector<int>> ans;
        // sort(intervals.begin(), intervals.end());
        int s = intervals[0][0], e = intervals[0][1];
        for(int i=1; i<n; i++){
            if(intervals[i][0] <= e) e = max(e, intervals[i][1]);
            else{
                ans.push_back({s, e});
                s = intervals[i][0];
                e = intervals[i][1];
            }
        }
        ans.push_back({s, e});
        return ans;
    }
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> ans;
        int n = intervals.size(), i = 0;
        if(n == 0) return {newInterval};
        while(i < n and intervals[i][1] <= newInterval[0]){
            ans.push_back(intervals[i]);
            i++;
        }
        if(i == n) ans.push_back(newInterval);
        else if(newInterval[0] <= intervals[i][0]){
            ans.push_back(newInterval);
            ans.push_back(intervals[i]);
        }
        else{
            ans.push_back(intervals[i]);
            ans.push_back(newInterval);
        }
        i++;
        while(i < n){
            ans.push_back(intervals[i]);
            i++;
        }
        return merge(ans);
    }
};

//more optimized solutions: https://leetcode.com/problems/insert-interval/solutions/4885195/insert-interval/?envType=study-plan-v2&envId=top-interview-150
int main(){
    return 0;
}