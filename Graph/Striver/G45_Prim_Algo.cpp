#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
class Solution{
public:
	int spanningTree(int V, vector<vector<int>> adj[]){
		priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
		vector<int> vis(V, 0);
		pq.push({0, 0}); // {wt, node}
		int sum = 0;
		while(!pq.empty()){
			auto it = pq.top();
			pq.pop();
			int node = it.second;
			int wt = it.first;
			if(vis[node] == 1) continue;
			// add it to the mst
			vis[node] = 1;
			sum += wt;
			for(auto it : adj[node]){
				int adjNode = it[0];
				int edW = it[1];
				if(!vis[adjNode]){
					pq.push({edW, adjNode});
				}
			}
		}
		return sum;
	}
}; //TC: ElogE and SC: O(V + E)

//exact approach explained by striver:
vector<pair<pair<int, int>, int>> calculatePrimsMST(int n, int m, vector<pair<pair<int, int>, int>>& g){
    vector<vector<pair<int, int>>> adj(n+1);
    for(int i=0; i<m; i++){
        int u = g[i].first.first, v = g[i].first.second, w = g[i].second;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<pair<pair<int, int>, int>> ans;
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    vector<int> visited(n+1, 0);
    pq.push({0, 1, -1}); //wt node parent;
    int sum = 0;
    while(!pq.empty()){
        int weight = pq.top()[0];
        int node = pq.top()[1];
        int parent = pq.top()[2];
        pq.pop();
        if(visited[node]) continue;
        visited[node] = 1;
        sum += weight;
        if(parent != -1) ans.push_back({{parent, node}, weight});
        for(auto i : adj[node]){
            int neighbour = i.first, w = i.second;
            if(visited[neighbour] == 0){
                pq.push({w, neighbour, node});
            }
        }
    }
    return ans;   
} //Here, it was 1-based indexing, so we pushed 1 first, otherwise we push 0 first.

int main(){
    return 0;
}