#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/number-of-distinct-islands/1
//approach 1:
class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    void dfs(vector<vector<int>>& grid, int n, int m, int row, int col, vector<vector<bool>>& visited, string& str){
        visited[row][col] = 1;
        int drow[4] = {0, -1, 0, 1};
        int dcol[4] = {-1, 0, 1, 0};
        for(int i=0; i<4; i++){
            int ridx = row + drow[i];
            int cidx = col + dcol[i];
            if(isvalid(n, m, ridx, cidx) and visited[ridx][cidx] == 0 and grid[ridx][cidx] == 1){
                if(i == 0) str.push_back('L');
                else if(i == 1) str.push_back('U');
                else if(i == 2) str.push_back('R');
                else str.push_back('D');
                dfs(grid, n, m, ridx, cidx, visited, str);
            }
        }
        str.push_back('C');
    }
    public:
    int countDistinctIslands(vector<vector<int>>& grid){
        int n = grid.size(), m = grid[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, 0));
        unordered_set<string> s;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 1 and visited[i][j] == 0){
                    string str = "";
                    dfs(grid, n, m, i, j, visited, str);
                    s.insert(str);
                }
            }
        }
        return s.size();
    }
}; //code written by me using DFS and accepted!

//approach 2 (explained by STRIVER):
class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    void bfs(vector<vector<int>>& grid, int n, int m, int row, int col, vector<vector<bool>>& visited, vector<pair<int, int>>& v){
        queue<pair<int, int>> q;
        q.push({row, col});
        visited[row][col] = 1;
        v.push_back({0, 0});
        while(!q.empty()){
            int r = q.front().first, c = q.front().second;
            q.pop();
            int drow[4] = {0, -1, 0, 1};
            int dcol[4] = {-1, 0, 1, 0};
            for(int i=0; i<4; i++){
                int ridx = r + drow[i];
                int cidx = c + dcol[i];
                if(isvalid(n, m, ridx, cidx) and visited[ridx][cidx] == 0 and grid[ridx][cidx] == 1){
                    visited[ridx][cidx] = 1;
                    q.push({ridx, cidx});
                    v.push_back({ridx - row, cidx - col});
                }
            }
        }
    }
    public:
    int countDistinctIslands(vector<vector<int>>& grid){
        int n = grid.size(), m = grid[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, 0));
        set<vector<pair<int, int>>> s;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 1 and visited[i][j] == 0){
                    vector<pair<int, int>> v;
                    bfs(grid, n, m, i, j, visited, v);
                    s.insert(v);
                }
            }
        }
        return s.size();
    }
};

int main(){
    return 0;
}