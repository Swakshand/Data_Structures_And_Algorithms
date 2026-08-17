#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//BF algo is a single-source shortest path algo. It also works in case of negative weights and negative cycles.
//It is applicable only in Directed Graphs. In case of an undirected graph, convert it into a directed graph.
//Edges can be given in "any order". But why only N-1 iterations? How to detect negative cycles? Explained in video @16 mins.
class Solution{
public:
	/*  Function to implement Bellman Ford
	*   edges: vector of vectors which represents the graph
	*   S: source vertex to start traversing graph with
	*   V: number of vertices
	*/
	vector<int> bellman_ford(int V, vector<vector<int>>& edges, int S) {
		vector<int> dist(V, 1e8);
		dist[S] = 0;
		for (int i = 0; i < V - 1; i++) {
			for (auto it : edges) {
				int u = it[0];
				int v = it[1];
				int wt = it[2];
				if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
					dist[v] = dist[u] + wt;
				}
			}
		}
		// Nth relaxation to check negative cycle
		for (auto it : edges) {
			int u = it[0];
			int v = it[1];
			int wt = it[2];
			if (dist[u] != 1e8 && dist[u] + wt < dist[v]) return { -1};
		}
		return dist;
	}
}; //TC: E*V and SC: O(V)

int main(){
    return 0;
}