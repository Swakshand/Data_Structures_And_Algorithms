//*****tough******
//find unique elements(non-repeating) from an array:
//M1: by checking every element whether it occurs more than once or not(using bool check), and printing the single occured element 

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
//     for(int i=0; i<n; i++){
//         bool check=0;
//         for(int j=0; j<n; j++){
//             if(i!=j){
//                 if(array[i]==array[j]){
//                     check=1;
//                     break;
//                 }
//                 else{
//                     continue;
//                 }
//             }
//         }
//         if(check==0){
//             cout<<array[i]<<endl;
//         }
//     }
//     return 0;
// }  
//but the above code is too slow. a more efficient code is:

//M2: by deleting the repeating elements from the array, and printing the final array
// #include<iostream>
// #include<array>
// using namespace std;
// void deleteelement(int array[], int n, int x){
//     for(int i=0; i<n; i++){
//         if(array[i]==x){
//             array[i]=0;
//         }
//     }
//     for(int i=0; i<n; i++){
//         if(array[i]==0){
//             for(int j=i; j<n; j++){
//                 array[j]=array[j+1];
//             }
//             n=n-1;
//             i=i-1;
//         }
//     }
// }
// int main(){
//     int n;
//     cout<<"enter the size of array: "<<endl;
//     cin>>n;
//     int array[n];
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//         cout<<endl;
//     }
//     for(int i=0; i<n; i++){
//         bool check=0;
//         for(int j=0; j<n; j++){
//             if(i!=j){
//                 if(array[i]==array[j]){
//                     check=1;
//                     break;
//                 }
//                 else{
//                     continue;
//                 }
//             }
//         }
//         if(check==1){
//             deleteelement(array,n,array[i]);
//         }
//     }
//     int arrSize = sizeof(array)/sizeof(array[0]);
//     for(int i=0; i<arrSize; i++){
//         cout<<array[i]<<endl;
//     }
//     return 0;
// }
//the above code doesnt work

//M3: by checking every element how many times has it occured, and printing all single occured elements(this code is very very easy)
//M4: by using XOR, ie, doing the XOR of similar elements, so that their resultant is 0. the code is also efficient. this code works only when the repeating elements are present in even numbers
//TC: O(n^2). but if there is only 1 unique element, and the reapeting elements are present in even nos. then we can XOR all the elements of the array, and print the ans. TC: O(n), as we will apply only 1 for loop.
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
//     for(int i=0; i<n; i++){
//         for(int j=0; j<n; j++){
//             if((i!=j) && (array[i]==array[j])){
//                 int temp=(array[i]^array[j]);
//                 array[i]=temp;
//                 array[j]=temp;
//             }
//         }
//     }
//     for(int i=0; i<n; i++){
//         if(array[i]!=0){
//             cout<<"unique element: "<<array[i]<<endl;
//         }
//     }
//     //best code:
//     // int ans=0;
//     // for(int i=0; i<n; i++){
//     //     ans=ans^array[i];
//     // }
//     // return ans;
//     return 0;
// }

//Q) if the no. of occurances of all nos. in an array is unique, then return true, otherwise false
// #include<iostream>
// using namespace std;
// int main(){
//     int n;
//     cout<<"enter the size of array: "<<endl;
//     cin>>n;
//     int array[n];
//     int arr[300];
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//         cout<<endl;
//     }
//     for(int i=0; i<n;i++){
//         int count=0;
//         bool flag=0;
//         for(int k=0; k<i; k++){
//             if(array[i]==array[k]){
//                 flag=1;
//             }
//         }
//         if(flag==0){
//             for(int j=0; j<n; j++){
//                 if(array[i]==array[j]){
//                     count = count + 1;
//                 }
//             }
//         }
//         arr.append(count);
//     }
//     int size = sizeof(arr) / sizeof(arr[0]);
//     for(int i=0; i<size; i++){
//         for(int j=0; j<size; j++){
//             if((i!=j) and (arr[i]==arr[j])){
//                 cout<<"false"<<endl;
//             }
//             else{
//                 cout<<"true"<<endl;
//             }
//         }
//     }
//     return 0; }
//the above code will work if the correct code of append will be found;

//vector is a type of dynamic array, ie, its size can be modified at runtime
//tough
//Q) there are n elements in an array, 1,2,3,...,n-1, and 1 element among these elements is repeated twice. find that no. using most optimised code(ie, using XOR)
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
//     int ans=0;
//     for(int i=0; i<n; i++){
//         ans=ans^array[i];  //saare array waale no.s ko aapas me xor krwa rahe hain
//     }
//     for(int i=1; i<n; i++){
//         ans=ans^i;  //unko fir 1 to (n-1) no.s se bhi xor krwa rahe hain.
//     }
//     cout<<ans<<endl;
//     return 0; }

//tough
//(This was homework)leetcode problem 442: find all duplicates in an array
// accepted answer:
// vector<int> result;
// for(int n: nums){
//     n=abs(n);
//     if(nums[n-1]>0) nums[n-1]*=-1;
//     else result.push_back(n);
// }
// return result;

//the below one is my code with linear run time. works perfectly alright

// #include<iostream>
// using namespace std;
// int main(){
//     int n;
//     cout<<"enter the size of array: "<<endl;
//     cin>>n;
//     int array[n];
//     int j=0; 
//     int result[n/2];
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//         cout<<endl;
//     }
//     for(int i=0; i<n; i++){
//         array[(abs(array[i]))-1]=(-1)*array[abs((array[i]))-1];
//         if((array[abs((array[i]))-1]) > 0){
//             result[j]=abs(array[i]);
//             j=j+1;
//         }
//     }
//     for(int i=0; i<j; i++){
//         cout<<result[i]<<endl;
//     }
//     return 0;
// }

//we are given 2 arrays of size N and M resp. Both the arrays are in non-decreaisng order. find the intersection of both the arrays in the same order
//if there are no common elements, then print -1.
// #include<iostream>
// using namespace std;
// int main(){
//     int arrayA[10]={2,4,6,8,10,12,14,16,18,20};
//     int arrayB[13]={1,3,5,7,9,11,13,15,17,19,21,23,25};
//     bool check=0;
//     if((arrayA[0] > arrayB[12]) or (arrayA[9] < arrayB[0])){
//         cout<<"-1"<<endl;
//     }
//     else{
//         for(int i=0; i<10; i++){      //but this is a more time taking approach
//             for(int j=0; j<13; j++){
//                 if(arrayA[i]<arrayB[j]){   //a little bit of optimization(bcz both the arrays are sorted in non-dec order).
//                     break;
//                 }
//                 if(arrayA[i]==arrayB[j]){
//                     cout<<arrayA[i]<<endl;
//                     arrayB[j]=(-1)*arrayB[j];
//                     check=1;
//                     break;
//                 }
//             }
//         }
//     }
//     if(check==0){
//         cout<<"-1"<<endl;
//     }
//     //try to think of an approach which runs in O(n) time.


// int i=0, j=0;       //only one loop runs here, so TC is less
// an optimized solution for the above question(this is 2-pointer approach):
// while(i<n and j<m){
//     if(arrA[i]<arrB[j]){
//         i++;
//     }
//     else if(arrA[i]==arrB[j]){
//         cout<<arrA[i]<<endl;
//         i++;
//         j++;
//     }
//     else{
//         j++;
//     }
// }


//     return 0; }

//pair sum problem(codestudio problem 401):
// #include<iostream>
// using namespace std;
// int main(){
//     int n, s;
//     cout<<"enter the size of array: ";
//     cin>>n;
//     cout<<"enter the integer: ";
//     cin>>s;
//     int array[n];
//     cout<<"enter the array:"<<endl;
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//         cout<<endl;
//     }
//     //sort(array.begin(), array.end())  //here, we write the code to sort the array, to get the ans that the question demands.
//     for(int i=0; i<n; i++){
//         for(int j=i; j<n; j++){
//             if((array[i]+array[j])>s){   //a little bit of optimization
//                 break;
//             }
//             else{
//                 if((array[i]+array[j])==s){
//                     cout<<array[i]<<" "<<array[j]<<endl;
//                     break;
//                 }
//             }
//         }
//     }
//     return 0;
//     //the code that was suggested in the video(exact same concept used):
//     // vector<vector<int>> pairSum(vector<int> &arr, int s){
//     //     vector< vector<int> > ans;
//     //     for(int i=0; i<arr.size(); i++){
//     //         for(int j=i+1; j<arr.size(); j++){
//     //             if(arr[i]+arr[j]==s){
//     //                 vector<int> temp;
//     //                 temp.push_back(min(arr[i],arr[j]));
//     //                 temp.push_back(max(arr[i],arr[j]));
//     //                 ans.push_back(temp);
//     //             }
//     //         }
//     //     }
//     //     sort(ans.begin(), ans.end())  //its a pre-defined function used to sort an array.
//     //     return ans;
//     // }
// }

//sort 0,1:
// #include<iostream>
// using namespace std;
// int main(){
//     int n;
//     cout<<"enter the size of array: ";
//     cin>>n;
//     int array[n];
//     cout<<"enter the array:"<<endl;
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//         cout<<endl;
//     }
//     int i=0;
//     int j=n-1;
//     //we solve this question by 2-pointer approach, as this 
//     while(i<j){
//         if(array[i]==0){
//             i++;
//         }
//         if(array[j]==1){
//             j--;
//         }
//         //agar yaha tak pohoch gye hain, iska mtlb, array[i]==1 and array[j]==0
//         if(array[i]==1 and array[j]==0){
//             swap(array[i], array[j]);
//             i++;
//             j--;
//         }
//         //alt code, as suggested in the video(both codes are equally effective and same time):
//         // while(array[i]==0 and i<j){
//         //     i++;
//         // }
//         // while(array[j]==1 and i<j){
//         //     j--;
//         // }
//         // if(i<j){
//         //     swap(array[i], array[j]);
//         //     i++;
//         //     j--;
//         // }
//     }
//     for(int i=0; i<n; i++){
//         cout<<array[i]<<" ";
//     }
//     cout<<endl;
//     return 0;
// }

//*********************tough*************************
//sort 0, 1, 2(using similar concepts)
#include<iostream>
using namespace std;
int main(){
    int n;
    cout<<"enter the size of array: ";
    cin>>n;
    int array[n];
    cout<<"enter the array:"<<endl;
    for(int i=0; i<n; i++){
        cin>>array[i];
        cout<<endl;
    }
    //this problem can be solved by DNF algorithm, refer to apna college video on this
    int low=0, mid=0, high=n-1;
    while(mid<=high){
        if(array[mid]==1){
            mid++;
        }
        if(array[mid]==0){
            swap(array[mid], array[low]);
            mid++;
            low++;
        }
        if(array[mid]==2){
            swap(array[mid], array[high]);
            high--;
            mid++;
        }
    }
    for(int i=0; i<n; i++){
        cout<<array[i]<<" ";
    }
    cout<<endl;
    return 0;
}