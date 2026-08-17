#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/dfs-traversal_630462?leftPanelTab=0
void dfs(int node, unordered_map<int, set<int>>& adjlist, unordered_map<int, bool>& visited, vector<int>& store){
    if(visited[node]==false){
        store.push_back(node);
        visited[node]=true;
        set<int> :: iterator it;
        for(it=adjlist[node].begin(); it!=adjlist[node].end(); it++){
            if(visited[*it]==false) dfs(*it, adjlist, visited, store);
        }
        // for(auto i:adjlist[node]){
        //     if(visited[i]==false) dfs(i, adjlist, visited, store);
        // } // same thing!(more simple)
    }
}

vector<vector<int>> depthFirstSearch(int V, int E, vector<vector<int>> &edges){
    unordered_map<int, set<int>> adjlist;
    for(int i=0; i<E; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adjlist[u].insert(v);
        adjlist[v].insert(u);
    }
    unordered_map<int, bool> visited;
    vector<vector<int>> ans;
    for(int i=0; i<V; i++){
        if(visited[i]==false){
            vector<int> store;
            dfs(i, adjlist, visited, store);
            ans.push_back(store);
            //store.clear(); //vector is automatically cleared
        }
    }
    return ans;
} //written by me and accepted. TC and SC both are linear(O(N)).

//HW: IMPLEMENT DFS USING A STACK DS(For ref, watch video of abdul bari on bfs & dfs)
int main(){
    return 0;
}