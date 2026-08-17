#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//**************************V. TOUGH****************************
//https://practice.geeksforgeeks.org/problems/largest-square-formed-in-a-matrix0806/1
class Solution{
public:
    int maxSquare(int n, int m, vector<vector<int>> mat){
        int maxsize=0;
        for(int j=0; j<m; j++){
            if(mat[0][j]==1) maxsize=1;
        }
        for(int i=0; i<n; i++){
            if(mat[i][0]==1) maxsize=1;
        }
        for(int i=1; i<n; i++){
            for(int j=1; j<m; j++){
                if(mat[i][j]>=1){
                    int n1=mat[i-1][j];
                    int n2=mat[i-1][j-1];
                    int n3=mat[i][j-1];
                    mat[i][j]=min(n1, min(n2, n3)) + 1;
                    maxsize=max(maxsize, mat[i][j]);
                }
            }
        }
        return maxsize;
    }
};
//solution video: https://www.youtube.com/watch?v=nZAyRZC8tko
//also explore the solution given by codehelp: 
int main(){
    return 0;
}