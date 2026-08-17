#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/shortest-path-in-an-unweighted-graph_981297?leftPanelTab=0&leftPanelTabValue=SUBMISSION
//absolute brute force: using recursion and backtracking:
void solve(int node, int t, vector<int>& ans, vector<int> v, int& size, unordered_map<int, vector<int>>& adj, vector<bool>& isVisited){
    v.push_back(node);
    isVisited[node] = true;
    if(node == t){
        if(v.size() < size){
            ans = v;
            size = v.size();
        }
        v.pop_back();
        isVisited[node] = false;
        return;
    }
    for(auto i : adj[node]){
        if(isVisited[i] == false) solve(i, t, ans, v, size, adj, isVisited);
    }
    v.pop_back();
    isVisited[node] = false;
}
vector<int> shortestPath(vector<pair<int,int>> edges, int n, int m, int s, int t){
    unordered_map<int, vector<int>> adj;
    for(int i=0; i<m; i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);
		adj[v].push_back(u);
    }
    vector<int> ans, v;
    vector<bool> isVisited(n+1);
    int size = INT_MAX;
    solve(s, t, ans, v, size, adj, isVisited);
    return ans;
} //but gave TLE after 5/10 testcases

//using BFS and Parent array:
#include<bits/stdc++.h>
vector<int> shortestPath(vector<pair<int,int>> edges, int n, int m, int s, int t){
    vector<vector<int>> adj(n+1);
    for(int i=0; i<m; i++){
        int u=edges[i].first;
        int v=edges[i].second;
        adj[u].push_back(v);
		adj[v].push_back(u);
    }
    vector<int> ans;
	vector<bool> visited(n+1, 0);
    vector<int> parent(n+1, -1);
    queue<int> q;
    q.push(s);
    visited[s] = true;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        if(node == t) break;
        for(auto i : adj[node]){
            if(!visited[i]){
                parent[i] = node;
                q.push(i);
                visited[i] = true;
            }
        }
    }
    ans.push_back(t);
    int i = parent[t];
    while(i != s){
        ans.push_back(i);
        i = parent[i];
    }
    ans.push_back(s);
    reverse(ans.begin(), ans.end());
    return ans;
} //accepted with 95% faster
//TC and SC: O(N+E).
int main(){
    return 0;
}