#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://practice.geeksforgeeks.org/problems/rat-in-a-maze-problem/1
class Solution{
    public:
    bool isPossible(int x, int y, vector<vector<int>> &m, vector<vector<int>> &isVisited, int n){
        if((x<n and y<n) and (x>=0 and y>=0) and (m[x][y] == 1) and (isVisited[x][y] != -1)) return true;
        else return false;
    }
    void solve(int x, int y, vector<vector<int>> &m, vector<vector<int>> &isVisited, int n, vector<string> &ans, string path){
        if(x==(n-1) && y==(n-1)){
            ans.push_back(path);
            return;
        }
        //visiting up:
        if(isPossible(x-1, y, m, isVisited, n)){
            path.push_back('U');
            isVisited[x-1][y]=-1;
            solve(x-1, y, m, isVisited, n, ans, path);
            isVisited[x-1][y]=1;
            path.pop_back();
        }
        //visiting left:
        if(isPossible(x, y-1, m, isVisited, n)){
            path.push_back('L');
            isVisited[x][y-1]=-1;
            solve(x, y-1, m, isVisited, n, ans, path);
            isVisited[x][y-1]=1;
            path.pop_back();
        }
        //visiting down:
        if(isPossible(x+1, y, m, isVisited, n)){
            path.push_back('D');
            isVisited[x+1][y]=-1;
            solve(x+1, y, m, isVisited, n, ans, path);
            isVisited[x+1][y]=1;
            path.pop_back();
        }
        //visiting right:
        if(isPossible(x, y+1, m, isVisited, n)){
            path.push_back('R');
            isVisited[x][y+1]=-1;
            solve(x, y+1, m, isVisited, n, ans, path);
            isVisited[x][y+1]=1;
            path.pop_back();
        }
    }
    vector<string> findPath(vector<vector<int>> &m, int n){
        vector<string> ans;
        vector<vector<int>> isVisited = m;
        string path="";
        if(m[0][0] != 0){
            isVisited[0][0]=-1;
            solve(0, 0, m, isVisited, n, ans, path);
        }
        sort(ans.begin(), ans.end());
        return ans;
    }
}; //code written by me and accepted
//Here, we had to print path in lexicographical order. So, 2 options: either sort the array after completion of function, or
//first go Down(D), then Left(L), then Right(R) and then Up(U).
//Worst case TC: O(4 ^ (N*N))(as for every block we have 4 options), and Worst case SC: O(N*M)
int main(){
    return 0;
}