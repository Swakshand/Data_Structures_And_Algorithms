#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/prerequisite-tasks/1
class Solution {
    public:
	bool isPossible(int N, int P, vector<pair<int, int>>& prerequisites) {
	    unordered_map<int, vector<int>> adj;
	    for(int i=0; i<P; i++){
	        int u = prerequisites[i].second, v = prerequisites[i].first;
	        adj[u].push_back(v);
	    }
	    vector<int> indegree(N, 0);
	    queue<int> q;
	    int count = 0;
	    for(auto i : adj){
	        vector<int> v = i.second;
	        for(auto j : v) indegree[j]++;
	    }
	    for(int i=0; i<N; i++){
	        if(indegree[i] == 0) q.push(i);
	    }
	    while(!q.empty()){
	        int node = q.front();
	        q.pop();
	        count++;
	        for(auto i : adj[node]){
	            indegree[i]--;
	            if(indegree[i] == 0) q.push(i);
	        }
	    }
	    if(count == N) return true;
	    return false;
	}
}; //very simple Q. Used Kahn's algo.

//same Q: https://www.geeksforgeeks.org/problems/course-schedule/1
class Solution{
  public:
    vector<int> findOrder(int n, int m, vector<vector<int>> prerequisites) {
        unordered_map<int, vector<int>> adj;
	    for(int i=0; i<m; i++){
	        int u = prerequisites[i][1], v = prerequisites[i][0];
	        adj[u].push_back(v);
	    }
	    vector<int> indegree(n, 0);
	    queue<int> q;
	    vector<int> ans;
	    for(auto i : adj){
	        vector<int> v = i.second;
	        for(auto j : v) indegree[j]++;
	    }
	    for(int i=0; i<n; i++){
	        if(indegree[i] == 0) q.push(i);
	    }
	    while(!q.empty()){
	        int node = q.front();
	        q.pop();
	        ans.push_back(node);
	        for(auto i : adj[node]){
	            indegree[i]--;
	            if(indegree[i] == 0) q.push(i);
	        }
	    }
	    vector<int> vec = {};
	    if(ans.size() < n) return vec;
	    return ans;
    }
};

int main(){
    return 0;
}