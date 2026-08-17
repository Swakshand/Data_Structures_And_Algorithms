//This video deals with Macros, Global variables,Inline functions, Default arguments, etc. VVI from CP perspective.
#include<bits/stdc++.h>
using namespace std;
int main(){
    int rows;
    cout<<"No. of rows in jaggered array: ";
    cin>>rows;
    int *numbers = new int[rows];
    for(int i=0; i<rows; i++){
        cout<<"Enter no. of columns: ";
        cin>>numbers[i];
    }
    int **array = new int*[rows];
    for(int i=0; i<rows; i++){
        array[i] = new int[numbers[i]];
    }
    cout<<"Enter the elements of array:"<<endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<numbers[i]; j++){
            cin>>array[i][j];
        }
    }
    cout<<"The required jaggered array is: "<<endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<numbers[i]; j++){
            cout<<array[i][j]<<" ";
        }
        cout<<"\n";
    }
    return 0;
}