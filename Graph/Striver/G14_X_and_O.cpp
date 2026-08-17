#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/replace-os-with-xs0052/1
//brute force: https://www.geeksforgeeks.org/problems/replace-os-with-xs0052/1
// The idea in this is we will use the flood fill algorithm, we will replace 'O' with any character lets say '-', For each cell
// that contains '-', perform a flood-fill operation starting from that cell. Once the flood-fill operations are complete, iterate
// through the entire matrix and replace '-' with 'X'.

class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    bool dfs(vector<vector<char>>& ans, int n, int m, int row, int col, vector<vector<bool>>& visited){
        if(!isvalid(n, m, row, col)) return false;
        if(visited[row][col] == 1) return true;
        if(ans[row][col] == 'X') return true;
        visited[row][col] = 1;
        int drow[4] = {0, -1, 0, 1};
        int dcol[4] = {-1, 0, 1, 0};
        bool res = true;
        for(int i=0; i<4; i++){
            int ridx = row + drow[i];
            int cidx = col + dcol[i];
            res = res and dfs(ans, n, m, ridx, cidx, visited);
        }
        if(res) ans[row][col] = 'X';
        return res;
    }
    public:
    vector<vector<char>> fill(int n, int m, vector<vector<char>> mat){
        vector<vector<bool>> visited(n, vector<bool>(m, 0));
        vector<vector<char>> ans = mat;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(mat[i][j] == 'O' and visited[i][j] == 0) bool b = dfs(ans, n, m, i, j, visited);
            }
        }
        return ans;
    }
}; //code written by me, but have some logical mistakes, and gave wrong answers on some testcases.

class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    void dfs(vector<vector<char>>& ans, int n, int m, int row, int col, vector<vector<bool>>& visited){
        if(ans[row][col] == 'X') return;
        visited[row][col] = 1;
        int drow[4] = {0, -1, 0, 1};
        int dcol[4] = {-1, 0, 1, 0};
        for(int i=0; i<4; i++){
            int ridx = row + drow[i];
            int cidx = col + dcol[i];
            if(isvalid(n, m, ridx, cidx) and visited[ridx][cidx] == 0 and ans[ridx][cidx] == 'O') dfs(ans, n, m, ridx, cidx, visited);
        }
    }
    public:
    vector<vector<char>> fill(int n, int m, vector<vector<char>> mat){
        vector<vector<bool>> visited(n, vector<bool>(m, 0));
        vector<vector<char>> ans = mat;
        for(int j=0; j<m; j++) dfs(ans, n, m, 0, j, visited);
        for(int j=0; j<m; j++) dfs(ans, n, m, n-1, j, visited);
        for(int i=0; i<n; i++) dfs(ans, n, m, i, 0, visited);
        for(int i=0; i<n; i++) dfs(ans, n, m, i, m-1, visited);
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(ans[i][j] == 'O' and visited[i][j] == 0) ans[i][j] = 'X';
            }
        }
        return ans;
    }
}; //written by me and accepted!

int main(){
    return 0;
}