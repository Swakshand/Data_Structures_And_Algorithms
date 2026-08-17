#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/number-of-provinces/description/
//approach 1: DFS
class Solution {
    public:
    void dfs(int node, vector<vector<int>>& isConnected, vector<bool>& visit) {
        visit[node] = true;
        for(int i=0; i<isConnected.size(); i++) {
            if (isConnected[node][i] && !visit[i]) dfs(i, isConnected, visit);
        }
    }
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        int numberOfComponents = 0;
        vector<bool> visit(n);
        for(int i=0; i<n; i++){
            if(!visit[i]){
                numberOfComponents++;
                dfs(i, isConnected, visit);
            }
        }
        return numberOfComponents;
    }
}; //TC: O(N^2) and SC: O(N)

//approach 2: BFS
class Solution {
    public:
    void bfs(int node, vector<vector<int>>& isConnected, vector<bool>& visit) {
        queue<int> q;
        q.push(node);
        visit[node] = true;
        while(!q.empty()){
            node = q.front();
            q.pop();
            for(int i=0; i<isConnected.size(); i++){
                if(isConnected[node][i] && !visit[i]){
                    q.push(i);
                    visit[i] = true;
                }
            }
        }
    }
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        int numberOfComponents = 0;
        vector<bool> visit(n);
        for(int i=0; i<n; i++){
            if(!visit[i]){
                numberOfComponents++;
                bfs(i, isConnected, visit);
            }
        }
        return numberOfComponents;
    }
}; //TC: O(N^2) and SC: O(N)

//approach 3: Union Find algo
class UnionFind {
    private:
    vector<int> parent, rank;
    int count;

    public:
    UnionFind(int size) {
        parent.resize(size);
        rank.resize(size, 0);
        count = size;
        for (int i = 0; i < size; i++) {
            parent[i] = i;
        }
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void union_set(int x, int y) {
        int xset = find(x), yset = find(y);
        if (rank[xset] < rank[yset]) parent[xset] = yset;
        else if (rank[xset] > rank[yset]) parent[yset] = xset;
        else {
            parent[yset] = xset;
            rank[xset]++;
        }
    }
};
class Solution {
    public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        UnionFind dsu(n);
        int numberOfComponents = n;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (isConnected[i][j] && dsu.find(i) != dsu.find(j)) {
                    numberOfComponents--;
                    dsu.union_set(i, j);
                }
            }
        }
        return numberOfComponents;
    }
}; //TC: O(N^2) and SC: O(N)

int main(){
    return 0;
}