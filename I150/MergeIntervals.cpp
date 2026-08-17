#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/merge-intervals/description/?envType=study-plan-v2&envId=top-interview-150
//approach 1: sort the intervals and then merge them
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<vector<int>> ans;
        sort(intervals.begin(), intervals.end());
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
}; //TC: O(nlogn) for sorting, O(n) for merging, overall O(nlogn)

//approach 2: use a priority queue to merge the intervals
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<vector<int>> ans;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        for(auto& interval : intervals) pq.push({interval[0], interval[1]});
        int s = pq.top().first, e = pq.top().second;
        pq.pop();
        while(!pq.empty()){
            auto curr = pq.top();
            pq.pop();
            if(curr.first <= e) e = max(e, curr.second);
            else{
                ans.push_back({s, e});
                s = curr.first;
                e = curr.second;
            }
        }
        ans.push_back({s, e});
        return ans;
    }
}; //TC: O(nlogn) for priority queue operations

int main(){
    return 0;
}