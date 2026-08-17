#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/distance-of-nearest-cell-having-1-1587115620/1
//approach 1: Brute-Force. TC:O(N*N*M*M)

//approach 2: Using BFS: 
class Solution{
    private:
    bool isvalid(int n, int m, int i, int j){
        if((i>=0 and i<n) and (j>=0 and j<m)) return true;
        return false;
    }
    public:
    vector<vector<int>> nearest(vector<vector<int>>& grid){
        int n = grid.size(), m = grid[0].size();
        vector<vector<int>> distance(n, vector<int>(m, 0));
        vector<vector<int>> visited(n, vector<int>(m, 0));
        queue<vector<int>> q;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j] == 1){q.push({i, j, 0}); visited[i][j] = 1;}
                else visited[i][j] = 0;
            }
        }
        while(!q.empty()){
            vector<int> v = q.front();
            q.pop();
            int i = v[0], j = v[1], dist = v[2];
            distance[i][j] = dist;
            int drow[4] = {0, -1, 0, 1};
            int dcol[4] = {-1, 0, 1, 0};
            for(int d=0; d<4; d++){
                int ridx = i + drow[d];
                int cidx = j + dcol[d];
                if(isvalid(n, m, ridx, cidx) and visited[ridx][cidx] == 0){
                    q.push({ridx, cidx, dist + 1});
                    visited[ridx][cidx] = 1;
                }
            }
        }
        return distance;
    }
};

//approach 3: Even less space, as we didn't use Visited DS.
class Solution{
private:
    bool isvalid(int n, int m, int i, int j){
        return (i >= 0 && i < n) && (j >= 0 && j < m);
    }
public:
    vector<vector<int>> nearest(vector<vector<int>>& grid){
        int n = grid.size(), m = grid[0].size();
        vector<vector<int>> ans(n, vector<int>(m, INT_MAX));
        queue<pair<int, int>> q;
        // Push all 1s into the queue and initialize their distance as 0
        for(int i = 0; i < n; i++){
            for(int j = 0; j < m; j++){
                if(grid[i][j] == 1){
                    q.push({i, j});
                    ans[i][j] = 0;
                }
            }
        }
        int drow[4] = {0, -1, 0, 1};
        int dcol[4] = {-1, 0, 1, 0};
        // Multi-source BFS
        while(!q.empty()){
            int i = q.front().first;
            int j = q.front().second;
            q.pop();
            for(int d = 0; d < 4; d++){
                int ridx = i + drow[d];
                int cidx = j + dcol[d];
                if(isvalid(n, m, ridx, cidx) && ans[ridx][cidx] > ans[i][j] + 1){
                    ans[ridx][cidx] = ans[i][j] + 1;
                    q.push({ridx, cidx});
                }
            }
        }
        return ans;
    }
};

int main(){
    return 0;
}