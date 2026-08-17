#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//approach 1: we pass into the fn., the color of the parent of the node:
class Solution{
    private:
    bool dfs(vector<int> adj[], int node, unordered_map<int, int>& visited, int col){
        if(col == -1 or col == 2) visited[node] = 1;
        else visited[node] = 2;
        for(auto i : adj[node]){
            if(visited[i] == visited[node]) return false;
            else if(visited[i] == 0){
                if(!dfs(adj, i, visited, visited[node])) return false;
            }
        }
        return true;
    }
    public:
	bool isBipartite(int V, vector<int> adj[]){
	    unordered_map<int, int> visited;
	    for(int i=0; i<V; i++){
	        if(visited[i] == 0){
	            if(!dfs(adj, i, visited, -1)) return false;
	        }
	    }
	    return true;
	}
}; //code written by me using DFS and accepted. Same code was explained by Striver.

int main(){
    return 0;
}