#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1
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
class Solution{
	public:
    int spanningTree(int V, vector<vector<int>> adj[]){
        vector<vector<int>> edges; //wt node1 node2
        for(int i=0; i<V; i++){
            for(auto e : adj[i]){
                int node1 = i, node2 = e[0], wt = e[1];
                edges.push_back({wt, node1, node2});
            }
        } //TC: O(M + V)
        sort(edges.begin(), edges.end()); //TC: O(MlogM)
        int ans = 0;
        DisjointSet ds(V);
        for(auto i : edges){
            int wt = i[0], node1 = i[1], node2 = i[2];
            if(ds.findUPar(node1) != ds.findUPar(node2)){
                ans += wt;
                ds.unionByRank(node1, node2);
            }
        } //TC :O(M * 4 * alpha * 2) = O(M)
        return ans;
    }
}; //code written by me and accepted.

int main(){
    //Disjoint Set is a DS which can be used in Kruskal's algo, and in detecting cycle in a graph, and can also be used to find out whether
    //2 nodes belong to the same component of graph or not. There are 2 imp operations in a disjoint set, one is findParent() or findSet(),
    //and another one is union() or unionSet(). We can implement it using Union by Rank & Path operation.
    return 0;
}