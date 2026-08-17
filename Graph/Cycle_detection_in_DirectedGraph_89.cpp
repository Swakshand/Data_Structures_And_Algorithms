#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/detect-cycle-in-a-directed-graph_1062626?leftPanelTab=0
bool dfs(int node, unordered_map<int, vector<int>>& adj, unordered_map<int, bool>& visited, unordered_set<int>& store){
  if(store.find(node) != store.end()) return true;
  if(visited[node]==false){
    store.insert(node);
    visited[node]=true;
    for(auto neighbour : adj[node]){
      bool ans=ans or dfs(neighbour, adj, visited, store);
      if(ans) return ans;
    }
  }
  return false;
}
int detectCycleInDirectedGraph(int n, vector<pair<int, int>>& edges){
  if(n==1) return 0;
  unordered_map<int, vector<int>> adj;
  for(int i=0; i<edges.size(); i++){
    int u=edges[i].first;
    int v=edges[i].second;
    adj[u].push_back(v);
  }
  unordered_map<int, bool> visited;
  unordered_set<int> store;
  bool ans=false;
  for(int i=1; i<=n; i++){
    if(visited[i]==false){
      ans=ans or dfs(i,adj,visited,store);
      if(ans) return 1;
    }
    store.clear();
  }
  return 0;
} //written by me and accepted. we used a set here. TC: O(N), and SC:O(N), where N: no. of nodes

bool dfs(int node, unordered_map<int, vector<int>>& adj, unordered_map<int, bool>& visited){
  if(visited[node]==true) return true;
  bool ans=false;
  if(visited[node]==false){
    visited[node]=true;
    for (auto neighbour : adj[node]) {
      ans = ans or dfs(neighbour, adj, visited);
      if(ans) return ans;
    }
  }
  return ans;
}
int detectCycleInDirectedGraph(int n, vector<pair<int, int>>& edges){
  if(n==1) return 0;
  unordered_map<int, vector<int>> adj;
  for(int i=0; i<edges.size(); i++){
    int u=edges[i].first;
    int v=edges[i].second;
    adj[u].push_back(v);
  }
  unordered_map<int, bool> visited;
  bool ans=false;
  for(int i=1; i<=n; i++){
    if(visited[i]==false){
      ans=ans or dfs(i,adj,visited);
      if(ans) return 1;
    }
    for(int i=1; i<=n; i++) visited[i]=false;
  }
  return 0;
} //locically better code(didnt use set even). better sc and tc. BUT JUST 1 TESTCASE DIDNT PASS
//I understood the logic behind this. there can be a case where none of the node is called twice, but still there exists a cycle

// bool dfs(int node, unordered_map<int, list<int>>& adj, unordered_map<int, bool>& visited, unordered_map<int, bool>& in_call){
//   if(visited[node]==true and in_call[node]==true) return true;
//   else if(visited[node]==true and in_call[node]==false) return false;
//   else{
//     visited[node]=true;
//     in_call[node]=true;
//     for(auto j : adj[node]){
//       bool ans=dfs(j,adj,visited,in_call);
//       if(ans) return ans;
//     }
//     in_call[node]=false;
//     return false;
//   }
// } //both fncs. are the same.
bool dfs(int node, unordered_map<int, list<int>>& adj, unordered_map<int, bool>& visited, unordered_map<int, bool>& in_call){
  if(visited[node]==true and in_call[node]==true) return true;
  else if(visited[node]==false){
    visited[node]=true;
    in_call[node]=true;
    for(auto j : adj[node]){
      bool ans=dfs(j,adj,visited,in_call);
      if(ans) return ans;
    }
    in_call[node]=false;
    return false;
  }
}
int detectCycleInDirectedGraph(int n, vector<pair<int, int>>& edges){
  if(n==1) return 0;
  unordered_map<int, list<int>> adj;
  for(int i=0; i<edges.size(); i++){
    int u=edges[i].first;
    int v=edges[i].second;
    adj[u].push_back(v);
  }
  unordered_map<int, bool> visited;
  unordered_map<int, bool> in_call;
  bool ans;
  for(int i=1; i<=n; i++){
    if(visited[i]==false){
      ans=dfs(i,adj,visited,in_call);
      if(ans) return 1;
    }
  }
  return 0;
} //logical code: as explained in video. TC: O(N) and SC: O(N).

int main(){
    return 0;
}