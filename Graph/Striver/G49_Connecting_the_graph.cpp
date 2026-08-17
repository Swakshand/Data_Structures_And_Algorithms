#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/connecting-the-graph/1
//approach 1: number of additional required edges = no. of components - 1:
class Solution {
    private:
    void dfs(unordered_map<int, vector<int>>& adj, vector<bool>& visited, int node){
        visited[node] = true;
        for(auto i : adj[node]){
            if(!visited[i]) dfs(adj, visited, i);
        }
    }
    public:
    int Solve(int n, vector<vector<int>>& edge) {
        int m = edge.size();
        if(m < n-1) return -1;
        int components = 0;
        unordered_map<int, vector<int>> Adj;
        for(auto i : edge){
            int u = i[0], v = i[1];
            Adj[u].push_back(v);
            Adj[v].push_back(u);
        }
        vector<bool> visited(n, 0);
        for(int i=0; i<n; i++){
            if(!visited[i]){
                components++;
                dfs(Adj, visited, i);
            }
        }
        return (components - 1);
    }
};

//approach 2: use BFS instead of DFS in above code.

//approach 3: use disjoint set to find number of distinct components in above code.

//approach 4: Kruskal's algo
class DisjointSet{
    vector<int> rank, parent, size;
    public:
    DisjointSet(int n){
        rank.resize(n+1, 0);
        parent.resize(n+1);
        size.resize(n+1);
        for(int i=0; i<=n; i++){
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findUPar(int node){
        if(node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }
    void unionByRank(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(rank[ulp_u] < rank[ulp_v]){
            parent[ulp_u] = ulp_v;
        }
        else if(rank[ulp_u] > rank[ulp_v]){
            parent[ulp_v] = ulp_u;
        }
        else{
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u] < size[ulp_v]){
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else{
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
class Solution {
    public:
    int Solve(int n, vector<vector<int>>& edge) {
        int m = edge.size();
        if(m < n-1) return -1;
        DisjointSet ds(n);
        int edges = 0;
        for(auto i : edge){
            int node1 = i[0], node2 = i[1];
            if(ds.findUPar(node1) != ds.findUPar(node2)){
                edges++;
                ds.unionByRank(node1, node2);
            }
        }
        return (n-1-edges);
    }
}; //code written by me and accepted!

//approach 5: Disjoint set again(explained by Striver):
class DisjointSet {
public:
    vector<int> rank, parent, size;
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findUPar(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = findUPar(parent[node]);
    }

    void unionByRank(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if (ulp_u == ulp_v) return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        }
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if (ulp_u == ulp_v) return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
class Solution {
public:
    int Solve(int n, vector<vector<int>>& edge) {
        DisjointSet ds(n);
        int cntExtras = 0;
        for (auto it : edge) {
            int u = it[0];
            int v = it[1];
            if (ds.findUPar(u) == ds.findUPar(v)) cntExtras++;
            else ds.unionBySize(u, v);
        }
        int cntC = 0;
        for (int i = 0; i < n; i++) {
            if (ds.parent[i] == i) cntC++;
        }
        int ans = cntC - 1;
        if (cntExtras >= ans) return ans;
        return -1;
    }
};

int main(){
    return 0;
}