#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/path-with-minimum-effort/1
class Solution{
    public:
    int MinimumEffort(int rows, int columns, vector<vector<int>>& heights){
        vector<vector<int>> dist(rows, vector<int>(columns, 1e9));
        dist[0][0] = 0;
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
        pq.push({0, 0, 0});
        while(!pq.empty()){
            int dis = pq.top()[0];
            int x = pq.top()[1];
            int y = pq.top()[2];
            pq.pop();
            // if(x == rows and y == columns) return dis; //we can also return here only
            int dr[4] = {0, -1, 0, 1};
            int dc[4] = {-1, 0, 1, 0};
            for(int i=0; i<4; i++){
                int newr = x + dr[i], newc = y + dc[i];
                if(newr >= 0 and newr < rows and newc >= 0 and newc < columns){
                    if(dist[newr][newc] > max(dis, abs(heights[x][y] - heights[newr][newc]))){
                        dist[newr][newc] = max(dis, abs(heights[x][y] - heights[newr][newc]));
                        pq.push({dist[newr][newc], newr, newc});
                    }
                }
            }
        }
        return dist[rows-1][columns-1];
    }
}; //code written by me and accepted. Another variation of Dijkstra. TC: O(ElogV) = O(n * m * 4 * log(n * m)). SC: O(n * m)

int main(){
    return 0;
}