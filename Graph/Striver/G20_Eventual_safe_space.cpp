#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/eventual-safe-states/1
class Solution{
    private:
    bool dfs(vector<int> adj[], vector<int>& visited, vector<int>& iscycle, int node){
        visited[node] = 1;
        iscycle[node] = 1;
        for(auto i : adj[node]){
            if(visited[i] and iscycle[i]) return false;
            else if(!visited[i]){
                if(!dfs(adj, visited, iscycle, i)) return false;
            }
        }
        iscycle[node] = 0;
        return true;
    }
    public:
    vector<int> eventualSafeNodes(int V, vector<int> adj[]){
        vector<int> ans;
        vector<int> visited(V, 0);
        vector<int> iscycle(V, 0);
        for(int i=0; i<V; i++){
            if(visited[i] == 0){
                bool b = dfs(adj, visited, iscycle, i);
            }
        }
        for(int i=0; i<V; i++){
            if(!iscycle[i]) ans.push_back(i);
        }
        return ans;
    }
}; //written by me and accepted! Same TC as DFS.

//approach 2: using TopoSort concept:
class Solution {
public:
	vector<int> eventualSafeNodes(int V, vector<int> adj[]) {
		vector<int> adjRev[V];
		int indegree[V] = {0};
		for (int i = 0; i < V; i++) {
			// i -> it
			// it -> i
			for (auto it : adj[i]) {
				adjRev[it].push_back(i);
				indegree[i]++;
			}
		}
		queue<int> q;
		vector<int> safeNodes;
		for (int i = 0; i < V; i++) {
			if (indegree[i] == 0) q.push(i);
		}
		while (!q.empty()) {
			int node = q.front();
			q.pop();
			safeNodes.push_back(node);
			for (auto it : adjRev[node]) {
				indegree[it]--;
				if (indegree[it] == 0) q.push(it);
			}
		}
		sort(safeNodes.begin(), safeNodes.end());
		return safeNodes;
	}
};

int main(){
    return 0;
}