#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/bipartite-graph/1
//approach 1:
class Solution{
    private:
    bool bfs(vector<int> adj[], int node, unordered_map<int, bool>& visited, unordered_map<int, bool>& colour){
        queue<int> q;
        q.push(node);
        visited[node] = true;
        colour[node] = 1;
        while(!q.empty()){
            int frontnode = q.front();
            bool col = colour[frontnode];
            q.pop();
            for(auto i : adj[frontnode]){
                if(visited[i] == true and colour[i] ==  col) return false;
                if(visited[i] == false){
                    visited[i] = true;
                    colour[i] = !col;
                    q.push(i);
                }
            }
        }
        return true;
    }
    public:
	bool isBipartite(int V, vector<int> adj[]){
	    unordered_map<int, bool> visited;
	    unordered_map<int, bool> colour;
	    for(int i=0; i<V; i++){
	        if(visited[i] == false){
	            if(!bfs(adj, i, visited, colour)) return false;
	        }
	    }
	    return true;
	}
}; //written by me using BFS and accepted.

//same approach: using only visited DS, and not the coloured map
class Solution{
    private:
    bool bfs(vector<int> adj[], int node, unordered_map<int, int>& visited){
        queue<int> q;
        q.push(node);
        visited[node] = 1;
        while(!q.empty()){
            int frontnode = q.front();
            int col = visited[frontnode];
            q.pop();
            for(auto i : adj[frontnode]){
                if(visited[i] == col) return false;
                else if(visited[i] == 0){
                    if(col == 1) visited[i] = 2;
                    else visited[i] = 1;
                    q.push(i);
                }
            }
        }
        return true;
    }
    public:
	bool isBipartite(int V, vector<int> adj[]){
	    unordered_map<int, int> visited;
	    for(int i=0; i<V; i++){
	        if(visited[i] == 0){
	            if(!bfs(adj, i, visited)) return false;
	        }
	    }
	    return true;
	}
}; //written by me and same soln was given by striver.

//approaach 2:
//any graph having no cycle is always bipertite.
//any graph having an even cycle length is always bipertite, & having odd cycle length is not bipertite.

int main(){
    return 0;
}