// *********** things to remember: ************
// 1)alw remember to check your code for the critical values like 0, 1, min and max value for the range, etc.
// 2)alw remember that any variable at any time should not should not exceed the maximum value of int, and for this we have to check for all possible inputs

//reversing integer
// #include<iostream>
// #include <math.h>
// #include <stdio.h>
// using namespace std;
// int main(){
//     int n;
//     int m;
//     int reverse=0;
//     cout<<"enter any integer: ";
//     cin>>n;
//     while(n!=0){
//         m=n%10;
//         if((reverse>INT_MAX/10) || (reverse<INT_MIN/10)){
//                 return 0;
//         }
//         reverse=m+(reverse*10);
//         n=n/10;
//     }
//     cout<<reverse<<endl;
//     return 0;
// }

//to find the compliment of an integer:
// #include<iostream>
// #include <math.h>
// #include <stdio.h>
// using namespace std;
// int main(){
//     int n;
//     int count=0;
//     cout<<"enter any integer: ";
//     cin>>n;
//     int INT_MAX=pow(2,31)-1;
//     int INT_MIN=-pow(2,31);
//     int m=n;
//     if(m>0){
//         while(m!=1){
//         m=m/2;
//         if((count>INT_MAX-1) || (count<INT_MIN)){
//             return 0;
//         }
//         count+=1;
//     }
//     int j=pow(2,(count+1))-1;
//     cout<<"the complement is: "<<j-n<<endl;
//     }
//     else{
//         cout<<"1";
//     }
//     return 0;  }
// ####### ALTERNATE CODE ##########
// int m=n;
// int mask=0;
// while(m!=0){
//     mask=(mask << 1) | 1;
//     n=m >> 1;
// }
// int ans = (~n) & mask;
// return ans;
// if(n==0){    //edge case, when n=0
//     return 1;
// }

//never miss the edge case in any question, after writing the code, alw try run your code on multiple values

//return true if the given integer is a power of 2
// #include<iostream>
// #include <math.h>
// #include <stdio.h>
// using namespace std;
// bool ispowerof2(int n){
//     int ans = 1;
//     for(int i=0; i<31; i++){   //for ans to be in range of integer, i can be taken as <30(as when i<31, the max value of ans will become 2^32, which is out of range of integers)
//         if(n==ans){
//             return 1;
//         }
//         //if(ans<INT_MAX/2)     //we can also include this line in our code
//         ans*=2;
//     }
//     return 0;
// }
// int main(){
//     cout<<ispowerof2(0)<<endl;
//     return 0; 
// }

//Arrays:
//Swap alternate elements
// #include<iostream>
// using namespace std;
// int main(){
//     int n;
//     cout<<"enter the size of array: "<<endl;
//     cin>>n;
//     int array[n];
//     for(int i=0; i<n; i++){ 
//         cin>>array[i];
//         cout<<endl;
//     }
    // if(n%2==0){
    //     for(int i=0; i<n-1; i=i+2){
    //         int j=array[i];
    //         array[i]=array[i+1];
    //         array[i+1]=j;
    //     }
    // }
    // else{
    //     for(int i=0; i<n-2; i=i+2){
    //         int j=array[i];
    //         array[i]=array[i+1];
    //         array[i+1]=j;
    //     }
    // }
    // for(int i=0; i<n; i+=2){     //smaller code
    //    if((i+1)<=(n-1)){
    //        int j=array[i];
    //        array[i]=array[i+1];
    //        array[i+1]=j;
    //    }
    // }
//     for(int i=0; i<n; i++){
//         cout<<array[i]<<endl;
//     }
//     return 0;
// }
