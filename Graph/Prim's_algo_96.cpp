#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/prim-s-mst_1095633?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
vector<pair<pair<int, int>, int>> calculatePrimsMST(int n, int m, vector<pair<pair<int, int>, int>>& g){
    if(m==n-1) return g;
    unordered_map<int, vector<pair<int, int>>> adj;
    for(int i=0; i<g.size(); i++){
        int u=g[i].first.first;
        int v=g[i].first.second;
        int w=g[i].second;
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }
    vector<int> key(n+1, INT_MAX);
    vector<bool> mst(n+1, false);
    vector<int> parent(n+1, -1);
    key[1]=0; //algo starts from here
    for(int i=1; i<n; i++){
        int mini=INT_MAX, u;
        //find min wali node
        for(int v=1; v<=n; v++){
            if(mst[v]==false and key[v]<mini){
                u=v;
                mini=key[v];
            }
        }
        //mark the min node as true;
        mst[u]=true;
        //check its adjescent nodes
        for(auto j:adj[u]){
            int v=j.first;
            int w=j.second;
            if(mst[v]==false and w<key[v]){
                parent[v]=u;
                key[v]=w;
            }
        }
    }
    vector<pair<pair<int, int>, int>> ans;
    for(int i=2; i<=n; i++) ans.push_back({{parent[i], i}, key[i]});
    return ans;
} //TC: O(N^2) + O(M) or simply O(N^2) and SC: O(N).
//Optimization: If we use minheap(Priority queue) here, we can find minimum node in O(1) time, which takes O(N) time here. So, Overall TC becomes O(NlogN)
//HW: Implement this using Priority Queue.

int main(){
    //Prim's algo is used to find Minimum spanning tree
    //Spanning Tree: When you convert a graph into a tree, such that it contains N nodes and N-1 edges, then it is a minimum spanning tree.
    //It means that no cycle should be present in the graph.
    //Also, any node should be reachable by every other node.
    return 0;
}