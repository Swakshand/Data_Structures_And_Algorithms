#include<bits/stdc++.h>
using namespace std;
#define MAX 5
//**************************tough******************************
class Solution{
    private:
    bool issafe(int x, int y, int n, vector<vector<int>> visited, vector<vector<int>>& m){
        if((x>=0 and x<n) and (y>=0 and y<n) and (visited[x][y]==0) and (m[x][y]==1)){
            return true;
        }
        else{
            return false;
        }
    }
    void backtrace(vector<vector<int>> &m, int n, string path, vector<string> &ans, vector<vector<int>> visited, int x, int y){
        //you have reached x, y here
        if((x==n-1) and (y==n-1)){
            ans.push_back(path);
            return;
        }
        visited[x][y]=1;
        //down
        int newx = x+1;
        int newy = y;
        if(issafe(newx, newy, n, visited, m)){
            path.push_back('D');
            backtrace(m,n,path,ans,visited,newx,newy);
            path.pop_back();
        }
        //left
        newx = x;
        newy = y-1;
        if(issafe(newx, newy, n, visited, m)){
            path.push_back('L');
            backtrace(m,n,path,ans,visited,newx,newy);
            path.pop_back();
        }
        //right
        newx = x;
        newy = y+1;
        if(issafe(newx, newy, n, visited, m)){
            path.push_back('R');
            backtrace(m,n,path,ans,visited,newx,newy);
            path.pop_back();
        }
        //up
        newx = x-1;
        newy = y;
        if(issafe(newx, newy, n, visited, m)){
            path.push_back('U');
            backtrace(m,n,path,ans,visited,newx,newy);
            path.pop_back();
        }
        visited[x][y]=0;
    }
    public:
    vector<string> findPath(vector<vector<int>> &m, int n){
        vector<string> ans;
        if(m[0][0]==0){
            return ans;
        }
        vector<vector<int>> visited=m;
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                visited[i][j]=0;
            }
        }
        string path="";
        backtrace(m, n, path, ans, visited, 0, 0);
        sort(ans.begin(), ans.end());
        return ans;
    }
}; //code that was provided in the video

vector<string> res;

bool isValid(int row, int col, int m[][MAX], int n)
{
    if (row >= 0 && row < n && col >= 0 && col < n
        && m[row][col] == 1) {
        return true;
    }
    return false;
}

void findPathHelper(int m[][MAX], int n, int x, int y,
                    int dx[], int dy[], string path)
{
    if (x == n - 1 && y == n - 1) {
        res.push_back(path);
        return;
    }
    string dir = "DLRU";
    for (int i = 0; i < 4; i++) {
        int row = x + dx[i];
        int col = y + dy[i];
        if (isValid(row, col, m, n)) {
            m[row][col] = 2; // used to track visited cells
                             // of matrix
            findPathHelper(m, n, row, col, dx, dy,
                           path + dir[i]);
            m[row][col]
                = 1; // mark it unvisited yet explorable
        }
    }
}

vector<string> findPath(int m[][MAX], int n)
{
    // dx, dy will be used to follow `DLRU` exploring
    // approach which is lexicographically sorted order
    int dx[] = { 1, 0, 0, -1 };
    int dy[] = { 0, -1, 1, 0 };
    if (m[0][0] == 1) {
        m[0][0] = 2;
        findPathHelper(m, n, 0, 0, dx, dy, "");
    }
    return res;
}

int main()
{
    int m[MAX][MAX] = { { 1, 0, 0, 0, 0 },
                        { 1, 1, 1, 1, 1 },
                        { 1, 1, 1, 0, 1 },
                        { 0, 0, 0, 0, 1 },
                        { 0, 0, 0, 0, 1 } };
    int n = sizeof(m) / sizeof(m[0]);

    findPath(m, n);

    for (int i = 0; i < res.size(); ++i)
        cout << res[i] << ' ';
    return 0;
} //most optimized solution according to GFG.
// Time Complexity: O(3^(n^2)). 
// Space Complexity: O(1); Since we are not using visited matrix.

int main(){
    return 0;
}