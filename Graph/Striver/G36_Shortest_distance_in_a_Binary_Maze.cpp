#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/shortest-path-in-a-binary-maze-1655453161/1
//Brute force code using recursion, but gave TLE after 26/125 TCs.
class Solution{
    private:
    bool isvalid(vector<vector<int>>& grid, vector<vector<int>>& visited, int n, int m, int x, int y){
        if(x >= 0 and x < n and y >= 0 and y < m and visited[x][y] == 0 and grid[x][y] == 1) return true;
        return false;
    }
    int solve(vector<vector<int>>& grid, vector<vector<int>>& visited, int n, int m, int x, int y, int dx, int dy){
        if(x == dx and y == dy) return 0;
        visited[x][y] = 1;
        int left = 1e8, right = 1e8, up = 1e8, down = 1e8;
        if(isvalid(grid, visited, n, m, x, y-1)) left = 1 + solve(grid, visited, n, m, x, y-1, dx, dy);
        if(isvalid(grid, visited, n, m, x-1, y)) up = 1 + solve(grid, visited, n, m, x-1, y, dx, dy);
        if(isvalid(grid, visited, n, m, x, y+1)) right = 1 + solve(grid, visited, n, m, x, y+1, dx, dy);
        if(isvalid(grid, visited, n, m, x+1, y)) down = 1 + solve(grid, visited, n, m, x+1, y, dx, dy);
        visited[x][y] = 0;
        return min(left, min(up, min(right, down)));
    }
    public:
    int shortestPath(vector<vector<int>>& grid, pair<int, int> source, pair<int, int> destination){
        if(grid[source.first][source.second] == 0 or grid[destination.first][destination.second] == 0) return -1;
        int n = grid.size(), m = grid[0].size();
        vector<vector<int>> visited(n, vector<int>(m, 0));
        int ans = solve(grid, visited, n, m, source.first, source.second, destination.first, destination.second);
        if(ans >= 1e8) return -1;
        return ans;
    }
};

//approach 2: using dijkstra's algo on n*m grid:
class Solution{
    private:
    bool isvalid(vector<vector<int>>& grid, int n, int m, int x, int y){
        if(x >= 0 and x < n and y >= 0 and y < m and grid[x][y] == 1) return true;
        return false;
    }
    public:
    int shortestPath(vector<vector<int>>& grid, pair<int, int> source, pair<int, int> destination){
        if(grid[source.first][source.second] == 0 or grid[destination.first][destination.second] == 0) return -1;
        int n = grid.size(), m = grid[0].size();
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
        dist[source.first][source.second] = 0;
        pq.push({0, source.first, source.second});
        while(!pq.empty()){
            int dis = pq.top()[0];
            int x = pq.top()[1];
            int y = pq.top()[2];
            pq.pop();
            if(isvalid(grid, n, m, x, y-1)){
                if(1 + dis < dist[x][y-1]){
                    dist[x][y-1] = 1 + dis;
                    pq.push({dist[x][y-1], x, y-1});
                }
            }
            if(isvalid(grid, n, m, x-1, y)){
                if(1 + dis < dist[x-1][y]){
                    dist[x-1][y] = 1 + dis;
                    pq.push({dist[x-1][y], x-1, y});
                }
            }
            if(isvalid(grid, n, m, x, y+1)){
                if(1 + dis < dist[x][y+1]){
                    dist[x][y+1] = 1 + dis;
                    pq.push({dist[x][y+1], x, y+1});
                }
            }
            if(isvalid(grid, n, m, x+1, y)){
                if(1 + dis < dist[x+1][y]){
                    dist[x+1][y] = 1 + dis;
                    pq.push({dist[x+1][y], x+1, y});
                }
            }
        }
        if(dist[destination.first][destination.second] == INT_MAX) return -1;
        return dist[destination.first][destination.second];
    }
}; //code written by me and accepted.

//note that here there is no need to use priority queue, as we dont need to store the min. distance, as every node is at a distance 1
class Solution{
    private:
    bool isvalid(vector<vector<int>>& grid, int n, int m, int x, int y){
        if(x >= 0 and x < n and y >= 0 and y < m and grid[x][y] == 1) return true;
        return false;
    }
    public:
    int shortestPath(vector<vector<int>>& grid, pair<int, int> source, pair<int, int> destination){
        if(grid[source.first][source.second] == 0 or grid[destination.first][destination.second] == 0) return -1;
        int n = grid.size(), m = grid[0].size();
        // priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
        queue<vector<int>> pq;
        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
        dist[source.first][source.second] = 0;
        pq.push({0, source.first, source.second});
        while(!pq.empty()){
            int dis = pq.front()[0];
            int x = pq.front()[1];
            int y = pq.front()[2];
            pq.pop();
            if(isvalid(grid, n, m, x, y-1)){
                if(1 + dis < dist[x][y-1]){
                    dist[x][y-1] = 1 + dis;
                    pq.push({dist[x][y-1], x, y-1});
                }
            }
            if(isvalid(grid, n, m, x-1, y)){
                if(1 + dis < dist[x-1][y]){
                    dist[x-1][y] = 1 + dis;
                    pq.push({dist[x-1][y], x-1, y});
                }
            }
            if(isvalid(grid, n, m, x, y+1)){
                if(1 + dis < dist[x][y+1]){
                    dist[x][y+1] = 1 + dis;
                    pq.push({dist[x][y+1], x, y+1});
                }
            }
            if(isvalid(grid, n, m, x+1, y)){
                if(1 + dis < dist[x+1][y]){
                    dist[x+1][y] = 1 + dis;
                    pq.push({dist[x+1][y], x+1, y});
                }
            }
        }
        if(dist[destination.first][destination.second] == INT_MAX) return -1;
        return dist[destination.first][destination.second];
    }
}; //we simple use a queue. Please watch the video for best clarification.

//In interview, we must use a for loop for traversing neighbours:
class Solution{
public:
    int shortestPath(vector<vector<int>> &grid, pair<int, int> source, pair<int, int> destination){
        if (source.first == destination.first && source.second == destination.second) return 0;
        // Create a queue for storing cells with their distances from source in the form {dist,{cell coordinates pair}}.
        queue<pair<int, pair<int, int>>> q;
        int n = grid.size();
        int m = grid[0].size();
        // Create a distance matrix with initially all the cells marked as unvisited and the source cell as 0.
        vector<vector<int>> dist(n, vector<int>(m, 1e9));
        dist[source.first][source.second] = 0;
        q.push({0, {source.first, source.second}});
        // The following delta rows and delts columns array are created such that each index represents each adjacent node that a cell may have  in a direction.
        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, 1, 0, -1};
        // Iterate through the maze by popping the elements out of the queue and pushing whenever a shorter distance to a cell is found.
        while (!q.empty()){
            auto it = q.front();
            q.pop();
            int dis = it.first;
            int r = it.second.first;
            int c = it.second.second;
            // Through this loop, we check the 4 direction adjacent nodes for a shorter path to destination.
            for (int i = 0; i < 4; i++){
                int newr = r + dr[i];
                int newc = c + dc[i];
                // Checking the validity of the cell and updating if dist is shorter.
                if (newr >= 0 && newr < n && newc >= 0 && newc < m && grid[newr][newc] == 1 && dis + 1 < dist[newr][newc]){
                    dist[newr][newc] = 1 + dis;
                    // Return the distance until the point when we encounter the destination cell.
                    if(newr == destination.first && newc == destination.second) return dis + 1;
                    q.push({1 + dis, {newr, newc}});
                }
            }
        }
        // If no path is found from source to destination.
        return -1;
    }
};

int main(){
    return 0;
}