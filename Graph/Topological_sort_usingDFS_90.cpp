#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Topological sort can be applied to graphs only which are DAG. so, if we are not able to find a valid topological sort, it means that a Cycle is present in that graph

//https://www.codingninjas.com/studio/problems/topological-sort_982938?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
void traverse(int node, unordered_map<int, vector<int>>& adj, unordered_map<int, bool>& visited, vector<int>& ans){
    visited[node]=true;
    if(adj[node].size()==0){
        ans.push_back(node);
        return;
    }
    for(auto j:adj[node]){
        if(visited[j]==false) traverse(j,adj,visited,ans);
    }
    ans.push_back(node);
}
vector<int> topologicalSort(vector<vector<int>> &edges, int v, int e){
    unordered_map<int, vector<int>> adj;
    for(int i=0; i<edges.size(); i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(v);
    }
    vector<int> ans;
    unordered_map<int, bool> visited;
    for(int i=0; i<v; i++){
        if(visited[i]==false){
            traverse(i,adj,visited,ans);
        }
    }
    reverse(ans.begin(), ans.end());
    return ans;
} //9/11 testcases passed then TLE
//Here, we got TLE because we used a map. If we would have used vector<bool>, we would have used much less time. The question was accepted when we used vector<bool>

//Hm stack me usi node ko dalenge, jiske aage jaana possible nhi hai, so that wo last me aaye
//TC: O(N+E)
//SC: O(N) for stack + O(N) for recursive call stack + O(N) for visited map = O(N) overall
void traverse(int node, unordered_map<int, vector<int>>& adj, vector<bool>& visited, stack<int> &s){
    visited[node]=true;
    for(auto j:adj[node]){
        if(visited[j]==false) traverse(j,adj,visited,s);
    }
    s.push(node);
}
vector<int> topologicalSort(vector<vector<int>> &edges, int v, int e){
    unordered_map<int, vector<int>> adj;
    for(int i=0; i<edges.size(); i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(v);
    }
    vector<bool> visited(v);
    stack<int> s;
    for(int i=0; i<v; i++){
        if(visited[i]==false) traverse(i,adj,visited,s);
    }
    vector<int> ans;
    while(!s.empty()){
        ans.push_back(s.top());
        s.pop();
    }
    return ans;
} //exact same logic as above question
//If we would vec<vec<int>> to make adjecency list, we would have used much less time

int main(){
    return 0;
}