#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Very imp. to understand why same algo will not work.
class Solution {
private:
	bool dfsCheck(int node, vector<int> adj[], int vis[], int pathVis[]) {
		vis[node] = 1;
		pathVis[node] = 1;
		// traverse for adjacent nodes
		for(auto it : adj[node]) {
			// when the node is not visited
			if(!vis[it]) {
				if(dfsCheck(it, adj, vis, pathVis)) return true;
			}
			// if the node has been previously visited but it has to be visited on the same path
			else if(pathVis[it]) return true;
		}
		pathVis[node] = 0;
		return false;
	}
public:
	bool isCyclic(int V, vector<int> adj[]) {
		int vis[V] = {0};
		int pathVis[V] = {0};
		for(int i = 0; i < V; i++) {
			if(!vis[i]) {
				if(dfsCheck(i, adj, vis, pathVis)) return true;
			}
		}
		return false;
	}
}; //TC: O(N + E) (as graph is directed), and O(N + 2E) if graph is undirected. SC: O(N)
//we can also do it with a single visited array. To mark visited, mark with 1& to mark pathvisited, mark with 2.

int main(){
    return 0;
}