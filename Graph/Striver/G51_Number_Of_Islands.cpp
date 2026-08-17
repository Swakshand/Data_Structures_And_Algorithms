#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/number-of-islands/1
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
    private:
    bool isvalid(int n, int m, int x, int y){
        if(x>=0 and x<n and y>=0 and y<m) return true;
        return false;
    }
    public:
    vector<int> numOfIslands(int n, int m, vector<vector<int>>& operators) {
        vector<vector<int>> v(n, vector<int>(m, 0));
        DisjointSet ds(n*m);
        vector<int> dx = {0, -1, 0, 1};
        vector<int> dy = {-1, 0, 1, 0};
        int count = 0;
        vector<int> ans;
        for(int i=0; i<operators.size(); i++){
            int x = operators[i][0], y = operators[i][1];
            if(v[x][y] == 1){
                ans.push_back(count);
                continue;
            }
            v[x][y] = 1;
            count++;
            for(int j=0; j<4; j++){
                int adjr = x + dx[j];
                int adjc = y + dy[j];
                if(isvalid(n, m, adjr, adjc) and v[adjr][adjc] == 1){
                    if(ds.findUPar((adjr * m) + adjc) != ds.findUPar((x * m) + y)){
                        ds.unionByRank((adjr * m) + adjc, (x * m) + y);
                        count--;
                    }
                }
            }
            ans.push_back(count);
        }
        return ans;
    }
}; //code as explained by Striver.

int main(){
    return 0;
}