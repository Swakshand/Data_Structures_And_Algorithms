//Dynamic memory allocation part-1:
#include<bits/stdc++.h>
using namespace std;
void update1(int n){
    n++;
}
void update2(int& n){
    n++;
}
// int& func(int a){
//     int num=a;
//     int& ans = num;
//     return ans;
// }
// int* fun(int n){
//     int *ptr=&n;
//     return ptr;
// }  //same mistake in both the above 2 funcs, and we know that mistake

int getsum(int *array, int n){
    int sum=0;
    for(int i=0; i<n; i++){
        sum+=array[i];
    }
    return sum;
}
int main(){
    //Reference variable: variable ek naam anek
    //means, same block of memory but different-different names. how to create a ref. variable:
    int i=5;
    int& j=i; //this is how we create a ref. variable. means if we do any operation with j, i will change accordingly and vice versa. means both i and j are same here
    cout<<i<<endl;
    i++;
    cout<<j<<endl;
    int n=10;
    cout<<"before update: "<<n<<endl;
    update1(n);
    cout<<"after update: "<<n<<endl; //bcz a copy is created, and not the actual variable is passed(pas by value concept).
    cout<<"before update: "<<n<<endl;
    update2(n);
    cout<<"after update: "<<n<<endl; //the output of this line will be 11. see video from 11min to know how & why
    //when we use a ref. var as a fn. argument, we say that we have done "pass by reference". in this concept, new mem is not created, and same block of mem is used, unlike pas by value concept, where a copy of the prev variables/data is created
    //Why do we need reference variables? ->ans is above!
    //watch video from 15min to 20min.

    //int n;
    //cin>>n;
    //int array[n]; //this is a very bad practice, as here, size of arr is getting known only at runtime, which is not good.
    //size of array must be known to us @ compile time only. its better to initialize the size of array with a v big no., like int arr[100000]
    //Q)Why the size of arr should be known @ compile time, & not @runtime? reason is explained in video @23min to 26min.
    //now, how to create a variable size array in the best possible way? We will have to use the heap memory, instead of stack memory, as there is a lot of mem space available in the heap mem, but the stack mem is of v. limited size, which is alloted only when the program is about to run
    //if we want to use the heap mem, we have to use the 'new' keyword. when we use the stack mem, it is called static mem. allocation, and if we use the heap mem, it is called dynamic mem allocation. Eg:
    //new char; //here we have dynamically allocated mem present in heap to the char. This statement has returned the address of the mem allocated dynamically in the heap mem
    //but we cant give any name to the created int, char, float, etc. we have to access them only using a pointer, like shown below
    //note-> pointer is alw. created here in stack mem
    char *ptr = new char;
    float *pointer = new float;
    //now, how to create an array in heap?
    //new int[5]; //mem has been allocated in heap for a 5 size int array(20 bytes). this line will give the address of the starting element of the arr, and we'll have to store that address in a pointer
    
    int n;
    cin>>n;
    int *arr = new int[n]; //the overall statement to create a variable size array in heap. here, 20bytes of mem has been allocated dynamically in the heap, & 8 bytes of mem has been allocated statically in the stack
    for(int i=0; i<n; i++){
        cin>>arr[i];
    } //taking input from the user. now we create a fn to get the sum of all elements of the arr.
    int ans=getsum(arr, n);
    cout<<"the sum of array elements is: "<<ans<<endl;

    //diff. b/w static and dynamic allocation-> see vid from 39min till last(MUST MUST WATCH).
    //we use delete keyword to manually free up/release from the heap mem
    delete ptr; //syntax for single element deletion
    delete []arr; //syntax for entire array deletion

    //VID_29 Begins here: Dynamic Memory Allocation of 2D Arr:
    //similarly as dicksussed in the last video, int array[m][n] is a very bad practice, ie, allocation mem @runtime for a 2d arr is a v.bad practice
    //watch the video from 7min to 12min to understand the complete info. and BTS
    int n;
    cin>>n;
    int** array = new int*[n]; //here, we have successfully created a double pointer,ie, we have created array of int* type
    for(int i=0; i<n; i++){
        array[i]=new int[n];
    } //creation done of a 2D array.
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cin>>array[i][j];
        }
        cout<<endl;
    }  //we take inputs for the 2d array
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cout<<array[i][j]<<" ";
        }
        cout<<endl;
    }  //we print input the 2d array

    //if the no. of rows and cols are diff:
    int row, col;
    cin>>row;
    cin>>col;
    for(int i=0; i<row; i++){
        array[i]=new int[n];
    } //creation done of a 2D array.
    for(int i=0; i<row; i++){
        for(int j=0; j<col; j++){
            cin>>array[i][j];
        }
        cout<<endl;
    }  //we take inputs for the 2d array
    for(int i=0; i<row; i++){
        for(int j=0; j<col; j++){
            cout<<array[i][j]<<" ";
        }
        cout<<endl;
    } //we print input the 2d array
    //VVI-> if we allocate any memory dynamically in heap, then, when our work gets over, we must freeup/release that memory manually. 
    //releasing mem(must see the video from 17min to last, to understand in depth functioning):
    for(int i=0; i<n; i++){
        delete []array[i];
    }
    delete []array;
    //Watch video 30 from start till end, imp from the perspective of CP
    return 0;
}