#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/shortest-path-in-undirected-graph-having-unit-distance/1
class Solution{
    public:
    vector<int> shortestPath(vector<vector<int>>& edges, int N, int M, int src){
        vector<vector<int>> adj(N);
        for(int i=0; i<M; i++){
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
    		adj[v].push_back(u);
        }
        vector<int> ans(N, -1);
        vector<bool> visited(N, 0);
        queue<pair<int, int>> q;
        q.push({src, 0});
        visited[src] = true;
        while(!q.empty()){
            pair<int, int> p = q.front();
            q.pop();
            int node = p.first, dist = p.second;
            ans[node] = dist;
            for(auto i : adj[node]){
                if(!visited[i]){
                    q.push({i, dist + 1});
                    visited[i] = true;
                }
            }
        }
        return ans;
    }
}; //code written by me and accepted (very simple)!

class Solution {
  public:
    vector<int> shortestPath(vector<vector<int>>& edges, int N,int M, int src){
    //Create an adjacency list of size N for storing the undirected graph.
        vector<int> adj[N]; 
        for(auto it : edges) {
            adj[it[0]].push_back(it[1]); 
            adj[it[1]].push_back(it[0]); 
        }
        //A dist array of size N initialised with a large number to 
        //indicate that initially all the nodes are untraversed.    
        int dist[N];
        for(int i = 0;i<N;i++) dist[i] = 1e9;
        //BFS Implementation.
        dist[src] = 0; 
        queue<int> q;
        q.push(src); 
        while(!q.empty()) {
            int node = q.front(); 
            q.pop(); 
            for(auto it : adj[node]) {
                if(dist[node] + 1 < dist[it]) {
                    dist[it] = 1 + dist[node]; 
                    q.push(it); 
                }
            }
        }
        // Updated shortest distances are stored in the resultant array ‘ans’.
        // Unreachable nodes are marked as -1. 
        vector<int> ans(N, -1);
        for(int i = 0;i<N;i++) {
            if(dist[i] != 1e9) {
                ans[i] = dist[i]; 
            }
        }
        return ans; 
    }
}; //code explained by Striver: same more or less.

int main(){
    return 0;
}