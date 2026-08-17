#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/find-the-number-of-islands/1
class Solution{
    private:
    void fill(int n, int m, int node1, int node2, int x2, int y2, unordered_map<int, vector<int>>& adj, vector<vector<char>>& grid){
        if((x2>=0 and x2<n) and (y2>=0 and y2<m) and (grid[x2][y2] == 1)){
                adj[node1].push_back(node2);
                adj[node2].push_back(node1);
        }
    }
    void dfs(int i, unordered_map<int, vector<int>>& adj, unordered_map<int, bool>& visited){
        if(visited[i] == 0){
            visited[i] = 1;
            for(auto j : adj[i]){
                if(visited[j] == 0) dfs(j, adj, visited);
            }
        }
    }
    public:
    int numIslands(vector<vector<char>>& grid){
        int n = grid.size(), m = grid[0].size();
        unordered_map<int, vector<int>> adj;
        unordered_map<int, bool> mp;
        int node = -1;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                node += 1;
                if(grid[i][j] == 1){
                    mp[node] = 1;
                    fill(n, m, node, node-m-1, i-1, j-1, adj, grid);
                    fill(n, m, node, node-m, i-1, j, adj, grid);
                    fill(n, m, node, node-m+1, i-1, j+1, adj, grid);
                    fill(n, m, node, node+1, i, j+1, adj, grid);
                    fill(n, m, node, node+m+1, i+1, j+1, adj, grid);
                    fill(n, m, node, node+m, i+1, j, adj, grid);
                    fill(n, m, node, node+m-1, i+1, j-1, adj, grid);
                    fill(n, m, node, node-1, i, j-1, adj, grid);
                    grid[i][j] = 0;
                }
            }
        }
        int ans = 0;
        unordered_map<int, bool> visited;
        for(int i=0; i<(m*n); i++){
            if(visited[i] == 0 and mp[i] == 1){
                ans++;
                dfs(i, adj, visited);
            }
        }
        return ans;
    }
}; //code written by me but gave wrong ans everytime!

//Using BFS, correct code is:
class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    void bfs(vector<vector<char>>& grid, int n, int m, int i, int j, map<pair<int, int>, bool>& visited){
        queue<pair<int, int>> q;
        q.push({i, j});
        visited[{i, j}] = 1;
        while(!q.empty()){
            pair<int, int> p = q.front();
            q.pop();
            int x = p.first, y = p.second;
            for(int a=-1; a<=1; a++){
                for(int b=-1; b<=1; b++){
                    int row = x-a, col = y-b;
                    if(isvalid(n, m, row, col) and grid[row][col] == '1' and !visited[{row, col}]){
                        q.push({row, col});
                        visited[{row, col}] = 1;
                    }
                }
            }
        }
    }
    public:
    int numIslands(vector<vector<char>>& grid){
        int n = grid.size(), m = grid[0].size();
        int ans = 0;
        map<pair<int, int>, bool> visited;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == '1' and visited[{i, j}] == 0){
                    ans++;
                    bfs(grid, n, m, i, j, visited);
                }
            }
        }
        return ans;
    }
}; //SC: O(N^2) + O(N^2), TC: O(N^2) roughly
//This question can also be done with DFS similarly

int main(){
    return 0;
}