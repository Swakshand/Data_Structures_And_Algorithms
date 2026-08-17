#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/number-of-provinces/1 (easiest graph Q)
//approach 1: using traversal techniques
class Solution {
    private:
    void dfs(unordered_map<int, vector<int>>& adj, vector<bool>& visited, int node){
        visited[node] = true;
        for(auto i : adj[node]){
            if(!visited[i]) dfs(adj, visited, i);
        }
    }
    public:
    int numProvinces(vector<vector<int>> adj, int V) {
        int ans = 0;
        unordered_map<int, vector<int>> Adj;
        for(int i=0; i<V; i++){
            for(int j=0; j<V; j++){
                if(i != j and adj[i][j] == 1) Adj[i].push_back(j);
            }
        }
        vector<bool> visited(V, 0);
        for(int i=0; i<V; i++){
            if(!visited[i]){
                ans++;
                dfs(Adj, visited, i);
            }
        }
        return ans;
    }
}; //using simple BFS or DFS traversal.

//approach 2: using DisjointSet DS
class DisjointSet{
    vector<int> rank, parent, size;
    public:
    DisjointSet(int n){
        rank.resize(n+1, 0); //for both 0-based and 1-based indexing.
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
    } //TC of both UnionByRank and UnionBySize is same and equal to O(4*alpha), almost equal to O(1), as value of ahpha is very close to 1.
};
class Solution {
    public:
    int numProvinces(vector<vector<int>> adj, int V) {
        DisjointSet ds(V);
        for(int i=0; i<V; i++){
            for(int j=0; j<V; j++){
                if(i != j and adj[i][j] == 1) ds.unionByRank(i, j);
            }
        }
        int ans = 0;
        for(int i=0; i<V; i++){
            if(ds.findUPar(i) == i) ans++; //takes O(4 * alpha)
        }
        return ans;
    }
};

class DisjointSet{
    public:
    vector<int> rank, parent, size;
    DisjointSet(int n){
        rank.resize(n+1, 0); //for both 0-based and 1-based indexing.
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
    } //TC of both UnionByRank and UnionBySize is same and equal to O(4*alpha), almost equal to O(1), as value of ahpha is very close to 1.
};
class Solution {
    public:
    int numProvinces(vector<vector<int>> adj, int V) {
        DisjointSet ds(V);
        for(int i=0; i<V; i++){
            for(int j=0; j<V; j++){
                if(i != j and adj[i][j] == 1) ds.unionByRank(i, j);
            }
        }
        int ans = 0;
        for(int i=0; i<V; i++){
            if(ds.parent[i] == i) ans++; //takes O(1)
        }
        return ans;
    }
};

int main(){
    return 0;
}