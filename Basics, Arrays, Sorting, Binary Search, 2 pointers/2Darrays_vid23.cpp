#include<bits/stdc++.h>
using namespace std;
bool ispresent(int array[][4], int target, int row, int col){ //if we specify the size of col, then it doesnt give error, otherwise it gives error
	for(int i=0; i<row; i++){
		for(int j=0; j<col; j++){
			if(array[i][j]==target){
				return 1;
			}
		}
	}
	return 0;
}
//function to give row-wise sum. Similarly, we can find the columnwise sum in a 2D array
void rowsum(int array[][4], int row, int col){
	for(int i=0; i<row; i++){
		int count=0;
		for(int j=0; j<col; j++){
			count = count + array[i][j];
		}
		cout<<count<<" ";
	}
	cout<<endl;
}

//*********************Tough***********************
//leetcode Q)54, spiral matrix.
void spiralOrder(int matrix[][4]){  //has been asked in many interviews
    vector<int> v;
    int n=3, m=4, count=0;
    int i=0, j=0;
    while(count<(m*n)){
        while(j<m and (matrix[i][j] != -101)){
            v.push_back(matrix[i][j]);
            count+=1;
            matrix[i][j]=-101;
            j+=1;
        }
        j-=1;
        i=i+1;
        while((i<n) and (matrix[i][j] != -101)){
            v.push_back(matrix[i][j]);
            count+=1;
            matrix[i][j]=-101;
            i+=1;
		}
		i=i-1;
        j=j-1;
        while((j>=0) and (matrix[i][j] != -101)){
            v.push_back(matrix[i][j]);
            count+=1;
            matrix[i][j]=-101;
            j-=1;
        }
		j=j+1;
        i=i-1;
        while((i>=0) and (matrix[i][j] != -101)){
            v.push_back(matrix[i][j]);
            count+=1;
            matrix[i][j]=-101;
            i-=1;
		}
        i=i+1;
        j=j+1;
    }
    for(int i:v){
		cout<<i<<" ";
	}
	cout<<endl;
}  //excellant code, faster than 100% of C++ solns.

//another more simpler solution of the above problem
// vector<int> spiralOrder(vector<vector<int> >& matrix) {
        
        
//         vector<int> ans;
//         int row = matrix.size();
//         int col = matrix[0].size();
        
//         int count = 0;
//         int total = row*col;
        
//         //index initialisation
//         int startingRow = 0;
//         int startingCol = 0;
//         int endingRow = row-1;
//         int endingCol = col-1;
        
        
//         while(count < total) {
            
//             //print starting row
//             for(int index = startingCol; count < total && index<=endingCol; index++) {
//                 ans.push_back(matrix[startingRow][index]);
//                 count++;
//             }
//             startingRow++;
            
//             //print ending column
//             for(int index = startingRow; count < total && index<=endingRow; index++) {
//                 ans.push_back(matrix[index][endingCol]);
//                 count++;
//             }
//             endingCol--;
            
//             //print ending row
//             for(int index = endingCol; count < total && index>=startingCol; index--) {
//                 ans.push_back(matrix[endingRow][index]);
//                 count++;
//             }
//             endingRow--;
            
//             //print starting column
//             for(int index = endingRow; count < total && index>=startingRow; index--) {
//                 ans.push_back(matrix[index][startingCol]);
//                 count++;
//             }
//             startingCol++;
//         } 
//         return ans;
//     }

//leetcode Q)48: You are given an n x n 2D matrix representing an image, rotate the image by 90 degrees (clockwise)
	void rotate(vector<vector<int>>& matrix){
        int n=matrix.size();
        int toprow=0, rightcol=0, bottomrow=0, leftcol=0, row=0, col=0, i=0;
        int count=0;
        while(row<(n/2)){
            if((n%2)==0){
                while((i<n-1) and count<(n*n)){
                    toprow=matrix[row][i];
                    rightcol=matrix[i][n-1-col];
                    bottomrow=matrix[n-1-row][n-1-i];
                    leftcol=matrix[n-1-i][col];
                    matrix[i][n-1-col]=toprow;
                    matrix[n-1-row][n-1-i]=rightcol;
                    matrix[n-1-i][col]=bottomrow;
                    matrix[row][i]=leftcol;
                    count=count+4;
                    i+=1;
                }
            }
            if((n%2)==1){
                while((i<n-1) and (count<(n*n)-1)){
                    toprow=matrix[row][i];
                    rightcol=matrix[i][n-1-col];
                    bottomrow=matrix[n-1-row][n-1-i];
                    leftcol=matrix[n-1-i][col];
                    matrix[i][n-1-col]=toprow;
                    matrix[n-1-row][n-1-i]=rightcol;
                    matrix[n-1-i][col]=bottomrow;
                    matrix[row][i]=leftcol;
                    count=count+4;
                    i+=1;
                }
            }
            row+=1;
            col+=1;
            i=row;
        }
	} //code written by me, logically absolutely correct, but didnt pass all test cases

//leetcode Q)240: search in a 2d matrix. https://leetcode.com/problems/search-a-2d-matrix-ii/description/
bool searchMatrix(vector<vector<int>>& matrix, int target){
    int rows=matrix.size(), cols=matrix[0].size();
    int row=0, col=cols-1;
    while(row<rows and col>=0){
        if(matrix[row][col]==target){ //similarly, we can also start from bottom-left corner
            return true;
        }
        if(matrix[row][col]<target){
            row+=1;
        }
        else{
            col-=1;
        }
    }
    return false;
}  //the best possible code, interseting Q)
//note-> alw, alw, alw try to find out patterns in the question, however tough it may seem. alw try to minimise the search space


int main(){
	//creation of 2-D array. mem me kaise kaam chl rha hai?
	//mem ke andar 2D array bhi ek linear array ke form me hi stored hai
	int arr[3][4]; //first no. depicts rows and 2nd no. depicts columns
	//cin>>arr[i][j] -> how to take input
	// for(int i=0; i<3; i++){  //row-wise input
	// 	for(int j=0; j<4; j++){
	// 		cin>>arr[i][j];
	// 	}
	// }
	//int arr2[3][4]={{1,2,3,4},{5,6,7,8},{9,10,11,12}};  //here, the 1st set of brackets depict 1st row, 2nd set of brackets depict 2nd row, and similarly 3rd one
	for(int i=0; i<4; i++){  //column wise input
		for(int j=0; j<3; j++){
			cin>>arr[j][i];
		}
	}
	for(int i=0; i<3; i++){
		for(int j=0; j<4; j++){
			cout<<arr[i][j]<<" ";
		}
		cout<<endl;
	}
	int target;
	cout<<"enter the element to be searched: ";
	cin>>target;
	if(ispresent(arr, target, 3, 4)){
		cout<<"element is present"<<endl;
	}
	else{
		cout<<"not found"<<endl;
	}
	// rowsum(arr, 3, 4);
	spiralOrder(arr);

	//VVI note: to check no. of rows in a 2D vector: v.size();
	//VVI note: to check no. of cols in a 2D vector: v[0].size();
	return 0;
}