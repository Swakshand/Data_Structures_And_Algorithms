#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/rotting-oranges/
//approach 1: Brute-Force

//code written by me using dfs, but gave wrong answers:
class Solution {
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    int dfs(vector<vector<int>>& grid, int n, int m, int i, int j, map<pair<int, int>, bool>& visited){
        // int ans = 0;
        // queue<pair<int, int>> q;
        // q.push({i, j});
        // visited[{i, j}] = 1;
        // while(!q.empty()){
        //     pair<int, int> p = q.front();
        //     q.pop();
        //     int x = p.first, y = p.second;
        //     if(isvalid(n, m, x, y-1) and grid[x][y-1] == 1 and !visited[{x, y-1}]){
        //         q.push({x, y-1});
        //         visited[{x, y-1}] = 1;
        //     }
        //     if(isvalid(n, m, x-1, y) and grid[x-1][y] == 1 and !visited[{x-1, y}]){
        //         q.push({x-1, y});
        //         visited[{x-1, y}] = 1;
        //     }
        //     if(isvalid(n, m, x, y+1) and grid[x][y+1] == 1 and !visited[{x, y+1}]){
        //         q.push({x, y+1});
        //         visited[{x, y+1}] = 1;
        //     }
        //     if(isvalid(n, m, x+1, y) and grid[x+1][y] == 1 and !visited[{x+1, y}]){
        //         q.push({x+1, y});
        //         visited[{x+1, y}] = 1;
        //     }
        // }
        // return ans;
        if(!isvalid(n, m, i, j) or grid[i][j] != 1 or visited[{i, j}]) return -1;
        visited[{i, j}] = 1;
        grid[i][j] = 2;
        int ans1 = 1 + dfs(grid, n, m, i, j-1, visited);
        int ans2 = 1 + dfs(grid, n, m, i-1, j, visited);
        int ans3 = 1 + dfs(grid, n, m, i, j+1, visited);
        int ans4 = 1 + dfs(grid, n, m, i+1, j, visited);
        return max(ans1, max(ans2, max(ans3, ans4)));
    }
    public:
    int orangesRotting(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        map<pair<int, int>, bool> visited;
        int ans = 0;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 2 and !visited[{i, j}]){
                    ans = max(ans, dfs(grid, n, m, i, j, visited));
                }
            }
        }
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 1) return -1;
            }
        }
        return ans;
    }
};
//Note, using DFS here is a very very big mistake, reason is explained in video @6 mins.

//code written by me and accepted with 46% better TC:
class Solution {
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    void bfs(vector<vector<int>>& grid, int n, int m, int row, int col, vector<vector<int>>& visited){
        queue<vector<int>> q;
        q.push({row, col, 0});
        // visited[row][col] = 1;
        while(!q.empty()){
            vector<int> v = q.front();
            q.pop();
            int i = v[0], j = v[1], time = v[2];
            if(isvalid(n, m, i, j-1) and grid[i][j-1] == 1 and (visited[i][j-1] == 0 or visited[i][j-1] > time + 1)){
                if(visited[i][j-1] == 0) visited[i][j-1] = time + 1;
                else visited[i][j-1] = min(visited[i][j-1], time + 1);
                q.push({i, j-1, visited[i][j-1]});
            }
            if(isvalid(n, m, i, j+1) and grid[i][j+1] == 1 and (visited[i][j+1] == 0 or visited[i][j+1] > time + 1)){
                if(visited[i][j+1] == 0) visited[i][j+1] = time + 1;
                else visited[i][j+1] = min(visited[i][j+1], time + 1);
                q.push({i, j+1, visited[i][j+1]});
            }
            if(isvalid(n, m, i-1, j) and grid[i-1][j] == 1 and (visited[i-1][j] == 0 or visited[i-1][j] > time + 1)){
                if(visited[i-1][j] == 0) visited[i-1][j] = time + 1;
                else visited[i-1][j] = min(visited[i-1][j], time + 1);
                q.push({i-1, j, visited[i-1][j]});
            }
            if(isvalid(n, m, i+1, j) and grid[i+1][j] == 1 and (visited[i+1][j] == 0 or visited[i+1][j] > time + 1)){
                if(visited[i+1][j] == 0) visited[i+1][j] = time + 1;
                else visited[i+1][j] = min(visited[i+1][j], time + 1);
                q.push({i+1, j, visited[i+1][j]});
            }
        }
    }
    public:
    int orangesRotting(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        int ans = 0;
        vector<vector<int>> visited(n, vector<int>(m, 0));
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 2) bfs(grid, n, m, i, j, visited);
            }
        }
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 1 and visited[i][j] == 0) return -1;
                if(grid[i][j] == 1) ans = max(ans, visited[i][j]);
            }
        }
        return ans;
    }
};

//STRIVER Code:
int orangesRotting(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), days = 0, tot = 0, cnt = 0;
    queue<pair<int, int>> rotten;
    for(int i = 0; i < m; ++i){
        for(int j = 0; j < n; ++j){
            if(grid[i][j] != 0) tot++;
            if(grid[i][j] == 2) rotten.push({i, j});
        }
    }
        
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};
    while(!rotten.empty()){
        int k = rotten.size();
        cnt += k; 
        while(k--){
            int x = rotten.front().first, y = rotten.front().second;
            rotten.pop();
            for(int i = 0; i < 4; ++i){
                int nx = x + dx[i], ny = y + dy[i];
                if(nx < 0 || ny < 0 || nx >= m || ny >= n || grid[nx][ny] != 1) continue;
                grid[nx][ny] = 2;
                rotten.push({nx, ny});
            }
        }
        if(!rotten.empty()) days++;
    }    
    return tot == cnt ? days : -1;
}

//A different code is explained in video from 14 min, please please please watch that code!!!

int main(){
    return 0;
}