#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/shortest-path-in-dag_8381897
//approach 1: using recursion & dp:
int dfs(vector<vector<pair<int, int>>>& adj, vector<bool>& visited, int i, int j){
    if(i == j) return 0;
    visited[i] = true;
    int ans = INT_MAX;
    for(auto node : adj[i]){
        if(!visited[node.first]){
            int val = dfs(adj, visited, node.first, j);
            if(val != INT_MAX) ans = min(ans, node.second + val);
        }
    }
    visited[i] = false;
    return ans;
}
vector<int> shortestPathInDAG(int n, int m, vector<vector<int>>& edges){
	vector<vector<pair<int, int>>> adj(n);
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(make_pair(v, edges[i][2]));
    }
    vector<int> ans(n, 0);
    vector<bool> visited(n, 0);
    for(int i=1; i<n; i++){
        ans[i] = dfs(adj, visited, 0, i);
        if(ans[i] >= INT_MAX) ans[i] = -1;
    }
    return ans;
} //recursion, but gave TLE.

#include<bits/stdc++.h>
int dfs(vector<vector<pair<int, int>>>& adj, vector<bool>& visited, int i, int j, vector<vector<int>>& dp){
    if(i == j) return 0;
    if(dp[i][j] != -1) return dp[i][j];
    visited[i] = true;
    int ans = INT_MAX;
    for(auto node : adj[i]){
        if(!visited[node.first]){
            int val = dfs(adj, visited, node.first, j, dp);
            if(val != INT_MAX) ans = min(ans, node.second + val);
        }
    }
    visited[i] = false;
    return dp[i][j] = ans;
}
vector<int> shortestPathInDAG(int n, int m, vector<vector<int>>& edges){
	vector<vector<pair<int, int>>> adj(n);
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(make_pair(v, edges[i][2]));
    }
    vector<int> ans(n, 0);
    vector<bool> visited(n, 0);
    vector<vector<int>> dp(n, vector<int>(n, -1));
    for(int i=1; i<n; i++){
        ans[i] = dfs(adj, visited, 0, i, dp);
        if(ans[i] >= INT_MAX) ans[i] = -1;
    }
    return ans;
} //using dp, but only 24/50 TCs passed!

int solve(int node, int end, unordered_map<int, vector<pair<int, int>>>& adj){
    if(node == end) return 0;
    int ans = INT_MAX/2;
    for(auto i : adj[node]){
        int neighbour = i.first, weight = i.second;
        ans = min(ans, weight + solve(neighbour, end, adj));
    }
    return ans;
}
int fastsolve(int node, int end, unordered_map<int, vector<pair<int, int>>>& adj, vector<vector<int>>& dp){
    if(node == end) return 0;
    if(dp[node][end] != -1) return dp[node][end];
    int ans = INT_MAX/2;
    for(auto i : adj[node]){
        int neighbour = i.first, weight = i.second;
        ans = min(ans, weight + solve(neighbour, end, adj));
    }
    dp[node][end] = ans;
    return dp[node][end];
}
vector<int> shortestPathInDAG(int n, int m, vector<vector<int>>& edges){
    unordered_map<int, vector<pair<int, int>>> adj;
    for(int i=0; i<m; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        int w = edges[i][2];
        adj[u].push_back({v, w});
    }
    vector<int> ans(n, 0);
    vector<vector<int>> dp(n, vector<int>(n, -1));
    for(int i=1; i<n; i++){
        int dist = fastsolve(0, i, adj, dp);
        if(dist == INT_MAX/2) ans[i] = -1;
        else ans[i] = dist;
    }
    return ans;
} //solved using recursion and dp, but gave TLE.

void traverse(int node, unordered_map<int, vector<int>>& adj, vector<bool>& visited, stack<int>& s){
    visited[node]=true;
    for(auto j:adj[node]){
        if(visited[j]==false) traverse(j,adj,visited,s);
    }
    s.push(node);
}
stack<int> topologicalSort(vector<vector<int>>& edges, int v, int e){
    unordered_map<int, vector<int>> adj;
    for(int i=0; i<edges.size(); i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(v);
    }
    vector<bool> visited(v);
    stack<int> s;
    for(int i=0; i<v; i++){
        if(visited[i]==false) traverse(i,adj,visited,s);
    }
    return s;
}
vector<int> shortestPathInDAG(int n, int m, vector<vector<int>>& edges){
	vector<vector<pair<int, int>>> adj(n);
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(make_pair(v, edges[i][2]));
    }
    stack<int> s=topologicalSort(edges,n,m);
    vector<int> ans(n, INT_MAX);
    vector<bool> visited(n, 0);
    visited[0]=true;
    ans[0]=0;
    while(!s.empty()){
        int front=s.top();
        s.pop();
        if(ans[front] != INT_MAX){
            for(auto j : adj[front]){
                int neighbour=j.first;
                int weight=j.second;
                ans[neighbour] = min(ans[neighbour], weight+ans[front]);
            }
        }
    }
    for(int i=1; i<n; i++){
        if(ans[i] >= INT_MAX/10) ans[i]=-1;
    }
    return ans;
} //as explained in video, using topological sort. We used 4 DS in this soln. TC and SC: O(N+E)
//more approaches: https://www.codingninjas.com/studio/library/shortest-path-in-a-directed-acyclic-graph
int main(){
    return 0;
}