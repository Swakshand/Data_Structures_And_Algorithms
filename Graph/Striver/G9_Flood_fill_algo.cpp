#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/flood-fill-algorithm1856/1
//approach 1: Recursion/DFS
class Solution{
    private:
    void solverec(vector<vector<int>>& image, int n, int m, int color, int newColor, int i, int j, map<pair<int, int>, bool>& visited){
        image[i][j] = newColor;
        visited[{i, j}] = 1;
        if((i>=0 and i<n) and (j-1>=0 and j-1<m) and (visited[{i, j-1}] == false) and (image[i][j-1] == color) ){
            solverec(image, n, m, color, newColor, i, j-1, visited);
        }
        if((i-1>=0 and i-1<n) and (j>=0 and j<m) and (visited[{i-1, j}] == false) and (image[i-1][j] == color)){
            solverec(image, n, m, color, newColor, i-1, j, visited);
        }
        if((i>=0 and i<n) and (j+1>=0 and j+1<m) and (visited[{i, j+1}] == false) and (image[i][j+1] == color)){
            solverec(image, n, m, color, newColor, i, j+1, visited);
        }
        if((i+1>=0 and i+1<n) and (j>=0 and j<m) and (visited[{i+1, j}] == false) and (image[i+1][j] == color)){
            solverec(image, n, m, color, newColor, i+1, j, visited);
        }
    }
    public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int newColor){
        int n = image.size(), m = image[0].size();
        int color = image[sr][sc];
        map<pair<int, int>, bool> visited;
        solverec(image, n, m, color, newColor, sr, sc, visited);
        return image;
    }
};

//approach 2: BFS
class Solution{
    public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int newColor){
        int n = image.size(), m = image[0].size();
        queue<pair<int, int>> q;
        map<pair<int, int>, bool> visited;
        int color = image[sr][sc];
        q.push({sr, sc});
        visited[{sr, sc}] = true;
        while(!q.empty()){
            pair<int, int> p = q.front();
            q.pop();
            int i = p.first, j = p.second;
            image[i][j] = newColor;
            if((i>=0 and i<n) and (j-1>=0 and j-1<m) and (visited[{i, j-1}] == false) and (image[i][j-1] == color)){
                q.push({i, j-1});
                visited[{i, j-1}] = true;
            }
            if((i-1>=0 and i-1<n) and (j>=0 and j<m) and (visited[{i-1, j}] == false) and (image[i-1][j] == color)){
                q.push({i-1, j});
                visited[{i-1, j}] = true;
            }
            if((i>=0 and i<n) and (j+1>=0 and j+1<m) and (visited[{i, j+1}] == false) and (image[i][j+1] == color)){
                q.push({i, j+1});
                visited[{i, j+1}] = true;
            }
            if((i+1>=0 and i+1<n) and (j>=0 and j<m) and (visited[{i+1, j}] == false) and (image[i+1][j] == color)){
                q.push({i+1, j});
                visited[{i+1, j}] = true;
            }
        }
        return image;
    }
}; //using BFS
//Similarly we can do with DFS

int main(){
    return 0;
}