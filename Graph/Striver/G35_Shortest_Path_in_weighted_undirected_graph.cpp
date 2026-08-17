#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/shortest-path-in-weighted-undirected-graph/1
class Solution{
    public:
    vector<int> shortestPath(int n, int m, vector<vector<int>>& edges){
        vector<vector<pair<int, int>>> adj(n+1);
        for(int i=0; i<m; i++){
            int u = edges[i][0];
            int v = edges[i][1];
            int w = edges[i][2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        vector<int> ans;
        vector<int> parent(n+1, -1);
        vector<int> dist(n+1, INT_MAX);
        dist[1] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, 1});
        while(!pq.empty()){
            int dis = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            for(auto i : adj[node]){
                int adjnode = i.first, edgeweight = i.second;
                if(dist[adjnode] > dis + edgeweight){
                    dist[adjnode] = dis + edgeweight;
                    pq.push({dist[adjnode], adjnode});
                    parent[adjnode] = node;
                }
            }
        }
        if(dist[n] == INT_MAX) return {-1};
        ans.push_back(n);
        int node = parent[n];
        while(node != -1){
            ans.push_back(node);
            node = parent[node];
        }
        ans.push_back(dist[n]);
        reverse(ans.begin(), ans.end());
        return ans;
    }
}; //code written by me and accepted! TC: O(ElogV) + O(N).

int main(){
    return 0;
}