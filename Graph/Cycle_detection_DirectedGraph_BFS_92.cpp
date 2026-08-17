#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Same question as video-89
//https://www.codingninjas.com/studio/problems/detect-cycle-in-a-directed-graph_1062626?leftPanelTab=0
//Logic used: we know that we can find a valid topological sort only on a DAG. So, we find the topological sort on the 
//given directed graph, and if the topological sort is valid, it means that the graph is acyclic, else it is Cyclic.
int detectCycleInDirectedGraph(int n, vector<pair<int, int>>& edges){
    unordered_map<int, vector<int>> adj; //create adj list
    int e=edges.size();
    for(int i=0; i<e; i++){
        int u=edges[i].first;
        int v=edges[i].second;
        adj[u].push_back(v);
    }
    //find all indegrees:
    vector<int> indegree(n);
    for(auto i:adj){
        for(auto j : i.second) indegree[j]++;
    }
    //0 indegree walon ko push krdo
    queue<int> q;
    for(int i=1; i<=n; i++){
        if(indegree[i]==0) q.push(i);
    }
    //do BFS:
    int count=0;
    while(!q.empty()){
        int front=q.front();
        q.pop();
        count++; //just increase the count by 1
        //neighbour ka indegree update kar do:
        for(auto neighbour : adj[front]){
            indegree[neighbour]--;
            if(indegree[neighbour]==0) q.push(neighbour);
        }
    }
    if(count==n) return false; //means valid topological sort is present(as there are n nodes in a valid topological sort) => graph is acyclic
    return true; //else, graph is cyclic
} //TC: O(N+E), ans SC:(O+E), exact same as last lecture.
int main(){
    return 0;
}