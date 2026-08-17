#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/number-of-enclaves/1
class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    void dfs(vector<vector<int>>& ans, int n, int m, int row, int col, vector<vector<bool>>& visited){
        if(ans[row][col] == 0) return;
        visited[row][col] = 1;
        int drow[4] = {0, -1, 0, 1};
        int dcol[4] = {-1, 0, 1, 0};
        for(int i=0; i<4; i++){
            int ridx = row + drow[i];
            int cidx = col + dcol[i];
            if(isvalid(n, m, ridx, cidx) and visited[ridx][cidx] == 0 and ans[ridx][cidx] == 1) dfs(ans, n, m, ridx, cidx, visited);
        }
    }
    public:
    int numberOfEnclaves(vector<vector<int>> &grid){
        int n = grid.size(), m = grid[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, 0));
        vector<vector<int>> ans = grid;
        int num = 0;
        for(int j=0; j<m; j++) dfs(ans, n, m, 0, j, visited);
        for(int j=0; j<m; j++) dfs(ans, n, m, n-1, j, visited);
        for(int i=0; i<n; i++) dfs(ans, n, m, i, 0, visited);
        for(int i=0; i<n; i++) dfs(ans, n, m, i, m-1, visited);
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(ans[i][j] == 1 and visited[i][j] == 0) num++;
            }
        }
        return num;
    }
}; //exact same as prev Q. Just used the same code(DFS).

class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    public:
    int numberOfEnclaves(vector<vector<int>> &grid){
        int n = grid.size(), m = grid[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, 0));
        vector<vector<int>> ans = grid;
        queue<pair<int, int>> q;
        int num = 0;
        for(int j=0; j<m; j++){
            if(ans[0][j] == 1) q.push({0, j});
        }
        for(int j=0; j<m; j++){
            if(ans[n-1][j] == 1) q.push({n-1, j});
        }
        for(int i=0; i<n; i++){
            if(ans[i][0] == 1) q.push({i, 0});
        }
        for(int i=0; i<n; i++){
            if(ans[i][m-1] == 1) q.push({i, m-1});
        }
        while(!q.empty()){
            pair<int, int> p = q.front();
            q.pop();
            int row = p.first, col = p.second;
            visited[row][col] = 1;
            int drow[4] = {0, -1, 0, 1};
            int dcol[4] = {-1, 0, 1, 0};
            for(int i=0; i<4; i++){
                int ridx = row + drow[i];
                int cidx = col + dcol[i];
                if(isvalid(n, m, ridx, cidx) and visited[ridx][cidx] == 0 and ans[ridx][cidx] == 1){
                    visited[ridx][cidx] = 1;
                    q.push({ridx, cidx});
                }
            }
        }
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(ans[i][j] == 1 and visited[i][j] == 0) num++;
            }
        }
        return num;
    }
}; //code written by me using BFS.
//We can directly mark as visited while we push the boundary 1s into the queue.

int main(){
    return 0;
}