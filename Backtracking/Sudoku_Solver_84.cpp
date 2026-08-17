#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/sudoku-solver_699919?leftPanelTab=0
bool isSafe(vector<vector<int>>& sudoku, int row, int col, int num){
    for(int c=0; c<9; c++){
        if(sudoku[row][c]==num) return false;
    }
    for(int r=0; r<9; r++){
        if(sudoku[r][col]==num) return false;
    }

    // if((row<=2) and (col<=2)){
    //     for(int i=0; i<=2; i++){
    //         for(int j=0; j<=2; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row<=2) and (col>=3 and col<=5)){
    //     for(int i=0; i<=2; i++){
    //         for(int j=3; j<=5; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row<=2) and (col>=6)){
    //     for(int i=0; i<=2; i++){
    //         for(int j=6; j<=8; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row>=3 and row<=5) and (col<=2)){
    //     for(int i=3; i<=5; i++){
    //         for(int j=0; j<=2; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row>=3 and row<=5) and (col>=3 and col<=5)){
    //     for(int i=3; i<=5; i++){
    //         for(int j=3; j<=5; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row>=3 and row<=5) and (col>=6)){
    //     for(int i=3; i<=5; i++){
    //         for(int j=6; j<=8; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row>=6) and (col<=2)){
    //     for(int i=6; i<=8; i++){
    //         for(int j=0; j<=2; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else if((row>=6) and (col>=3 and col<=5)){
    //     for(int i=6; i<=8; i++){
    //         for(int j=3; j<=5; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // }
    // else{
    //     for(int i=6; i<=8; i++){
    //         for(int j=6; j<=8; j++){
    //             if(sudoku[i][j]==num) return false;
    //         }
    //     }
    // } //Gadha majdoori

    for(int i=0; i<9; i++){
        if(sudoku[3*(row/3) + i%3][3*(col/3) + i%3] == num) return false;
    }
    return true;
}
bool solve(vector<vector<int>>& sudoku){
    for(int i=0; i<9; i++){
        for(int j=0; j<9; j++){
            if(sudoku[i][j]==0){
                for(int num=1; num<=9; num++){
                    if(isSafe(sudoku, i, j, num)){
                        sudoku[i][j]=num;
                        bool aagekasolution = solve(sudoku);
                        if(aagekasolution) return true;
                        else sudoku[i][j]=0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}
void solveSudoku(vector<vector<int>>& sudoku){
    solve(sudoku);
}

#include<bits/stdc++.h>
bool issafe(vector<vector<int>>& sudoku, int row, int col, int val){
    for(int i=0; i<9; i++){
        if(sudoku[i][col] == val) return false;
        if(sudoku[row][i] == val) return false;
    }
    for(int i=0; i<9; i++){
        if(sudoku[3*(row/3) + i/3][3*(col/3) + i%3] == val) return false;
    }
    return true;
}
bool solve(vector<vector<int>>& sudoku){
    for(int i=0; i<9; i++){
        for(int j=0; j<9; j++){
            if(sudoku[i][j] == 0){
                for(int val=1; val<=9; val++){
                    if(issafe(sudoku, i, j, val)){
                        sudoku[i][j] = val;
                        bool aage_ka_solution = solve(sudoku);
                        if(aage_ka_solution) return true;
                        else sudoku[i][j] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}
void solveSudoku(vector<vector<int>>& sudoku){
    bool ans = solve(sudoku);
}



//TC: O(9^m), where m is the no. of empty cells in the sudoku
//SC: O(1), because the matric occupies a const. space, and the no. of recursion calls can be maximum of 9*9=81. So, alw. a constant space problem

int main(){
    return 0;
}












#include<bits/stdc++.h>
bool isSafe(vector<vector<int>>& sudoku, int row, int col, int num){
    for(int c=0; c<9; c++){
        if(sudoku[row][c]==num) return false;
    }
    for(int r=0; r<9; r++){
        if(sudoku[r][col]==num) return false;
    }

    if((row<=2) and (col<=2)){
        for(int i=0; i<=2; i++){
            for(int j=0; j<=2; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row<=2) and (col>=3 and col<=5)){
        for(int i=0; i<=2; i++){
            for(int j=3; j<=5; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row<=2) and (col>=6)){
        for(int i=0; i<=2; i++){
            for(int j=6; j<=8; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row>=3 and row<=5) and (col<=2)){
        for(int i=3; i<=5; i++){
            for(int j=0; j<=2; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row>=3 and row<=5) and (col>=3 and col<=5)){
        for(int i=3; i<=5; i++){
            for(int j=3; j<=5; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row>=3 and row<=5) and (col>=6)){
        for(int i=3; i<=5; i++){
            for(int j=6; j<=8; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row>=6) and (col<=2)){
        for(int i=6; i<=8; i++){
            for(int j=0; j<=2; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else if((row>=6) and (col>=3 and col<=5)){
        for(int i=6; i<=8; i++){
            for(int j=3; j<=5; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    else{
        for(int i=6; i<=8; i++){
            for(int j=6; j<=8; j++){
                if(sudoku[i][j]==num) return false;
            }
        }
    }
    return true;
}
bool solve(vector<vector<int>>& sudoku){
    for(int i=0; i<9; i++){
        for(int j=0; j<9; j++){
            if(sudoku[i][j]==0){
                for(int num=1; num<=9; num++){
                    if(isSafe(sudoku, i, j, num)){
                        sudoku[i][j]=num;
                        bool aagekasolution = solve(sudoku);
                        if(aagekasolution) return true;
                        else sudoku[i][j]=0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}
void solveSudoku(vector<vector<int>>& sudoku){
    solve(sudoku);
}