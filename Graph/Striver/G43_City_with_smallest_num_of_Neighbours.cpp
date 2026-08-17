#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/1
class Solution {
    public:
    int findCity(int n, int m, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>> adj(n, vector<int>(n, 1e8));
        for(int i=0; i<m; i++){
            int u = edges[i][0], v = edges[i][1], w = edges[i][2];
            adj[u][v] = w;
            adj[v][u] = w;
        }
        for(int i=0; i<n; i++) adj[i][i] = 0;
        for(int via=0; via<n; via++){
	        for(int i=0; i<n; i++){
    	        for(int j=0; j<n; j++){
    	            adj[i][j] = min(adj[i][j], adj[i][via] + adj[via][j]);
    	        }
    	    }
	    }
	    int mincount = n, ans = -1;
	    for(int i=0; i<n; i++){
	        int count = 0;
	        for(int j=0; j<n; j++){
	            if(adj[i][j] <= distanceThreshold) count++;
	        }
	        if(count <= mincount){
	            mincount = count;
	            ans = i;
	        }
	    }
	    return ans;
    }
}; //written by me and accepted. Just used prev Q code.
//As the graph did not contain any negative cycle, it can be done using Dijkstra in better TC:

class Solution {
    public:
    int findCity(int n, int m, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<pair<int, int>>> adj(n);
        for(int i=0; i<m; i++){
            int u = edges[i][0], v = edges[i][1], w = edges[i][2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        int mincount = n, ans = -1;
        for(int i=0; i<n; i++){
            int count = 0;
            vector<int> dist(n, 1e8);
            dist[i] = 0;
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
            pq.push({0, i});
            while(!pq.empty()){
                int dis = pq.top().first, node = pq.top().second;
                pq.pop();
                for(auto i : adj[node]){
                    int neighbour = i.first, w = i.second;
                    if(dis + w < dist[neighbour]){
                        dist[neighbour] = dis + w;
                        pq.push({dist[neighbour], neighbour});
                    }
                }
            }
            for(int i=0; i<n; i++){
                if(dist[i] <= distanceThreshold) count++;
            }
            if(count <= mincount){
	            mincount = count;
	            ans = i;
	        }
        }
	    return ans;
    }
};

int main(){
    return 0;
}