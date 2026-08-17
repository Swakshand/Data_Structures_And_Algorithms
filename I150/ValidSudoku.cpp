#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/valid-sudoku/solutions/6108715/0-ms-runtime-beats-100-user-code-idea-algorithm-solving-step/?envType=study-plan-v2&envId=top-interview-150
//My Solution (Brute Force):
class Solution{
    public:
    bool isValidSudoku(vector<vector<char>>& board){
        vector<unordered_set<int>> v1(9);
        for(int i=0; i<9; i++){
            for(int j=0; j<9; j++){
                if(board[i][j] != '.'){
                    int num = board[i][j] - '0';
                    if(v1[i].find(num) != v1[i].end()) return false;
                    v1[i].insert(num);
                }
            }
        }
        vector<unordered_set<int>> v2(9);
        for(int i=0; i<9; i++){
            for(int j=0; j<9; j++){
                if(board[j][i] != '.'){
                    int num = board[j][i] - '0';
                    if(v2[i].find(num) != v2[i].end()) return false;
                    v2[i].insert(num);
                }
            }
        }
        vector<unordered_set<int>> v3(9);
        for(int i=0; i<9; i++){
            for(int j=0; j<9; j++){
                int box_no = ((3 * (i/3)) + (j/3));
                if(board[i][j] != '.'){
                    int num = board[i][j] - '0';
                    if(v3[box_no].find(num) != v3[box_no].end()) return false;
                    v3[box_no].insert(num);
                }
            }
        }
        return true;
    }
}; //TC: O(1) and SC: O(1), Better than 45%

//Best solution using Bitmasking:
// Intuition and Approach Using Bitmasks :
// Instead of using hash sets to track which numbers have appeared in rows, columns, and boxes, we can use a bitmask (integer) to store this information. Each bit in the bitmask represents a number from 1 to 9. By turning bits on and off, we can track whether a number has been seen or not.

// For example:

// The number 1 will be represented by 1 << 0 (i.e., 000000001).
// The number 2 will be represented by 1 << 1 (i.e., 000000010).
// We perform bitwise operations to quickly check and set bits.
// Algorithm Steps :
// Initialize 3 arrays of integers (rows, columns, and boxes):
// Each integer represents a bitmask of seen numbers for that row, column, or sub-box.
// Traverse the board:
// If the cell contains '.', skip it.
// Convert the character to an integer and compute its bitmask.
// Calculate the box index as (i // 3) * 3 + (j // 3).
// Use bitwise AND (&) to check if the number already exists in the row, column, or box.
// If the number is already present, return False.
// Otherwise, use bitwise OR (|) to mark the number as seen in the respective row, column, and box.
// Return True if no conflicts are found.
// Time Complexity :
// Time Complexity: O(1) because we always iterate over a fixed 81 cells.
// Space Complexity: O(1) since the space used for bitmasks is constant.
class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        int rows[9] = {0}, columns[9] = {0}, boxes[9] = {0};
        
        for (int i = 0; i < 9; ++i) {
            for (int j = 0; j < 9; ++j) {
                if (board[i][j] == '.') continue;
                
                int num = board[i][j] - '1'; // Convert '1'-'9' to 0-8
                int mask = 1 << num;         // Create bitmask for the number
                int boxIndex = (i / 3) * 3 + j / 3;
                
                // Check if the number is already set in the row, column, or box
                if (rows[i] & mask || columns[j] & mask || boxes[boxIndex] & mask) {
                    return false;
                }
                
                // Mark the number in the row, column, and box
                rows[i] |= mask;
                columns[j] |= mask;
                boxes[boxIndex] |= mask;
            }
        }
        return true;
    }
};

int main(){
    return 0;
}