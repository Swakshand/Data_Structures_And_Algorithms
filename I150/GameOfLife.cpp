//https://leetcode.com/problems/game-of-life/description/?envType=study-plan-v2&envId=top-interview-150
//My Solution, Brute Force, Better than 100%:
#include<bits/stdc++.h>
using namespace std;
class Solution{
    private:
    int check(vector<vector<int>>& board, int n, int m, int row, int col){
        vector<int> dx = {-1, 0, 1};
        vector<int> dy = {-1, 0, 1};
        int cnt = 0;
        for(int i=0; i<3; i++){
            for(int j=0; j<3; j++){
                if(i == 1 and j == 1) continue;
                int nrow = row + dx[i], ncol = col + dy[j];
                if(nrow >= 0 and nrow < n and ncol >= 0 and ncol < m){
                    if(board[nrow][ncol] == 1 or board[nrow][ncol] == -1) cnt++;
                }
            }
        }
        return cnt;
    }
    public:
    void gameOfLife(vector<vector<int>>& board){
        int n = board.size(), m = board[0].size();
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                int res = check(board, n, m, i, j);;
                if(board[i][j] == 1){
                    if(res < 2) board[i][j] = -1;
                    else if(res < 4) board[i][j] = 1;
                    else board[i][j] = -1;
                }
                else if(res == 3) board[i][j] = 2;
            }
        }
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(board[i][j] == 2) board[i][j] = 1;
                if(board[i][j] == -1) board[i][j] = 0;
            }
        }
    }
};

int main(){
    return 0;
}