//*******************tough**********************
//Program to find the pivot index(ie, index of the minima element in an ascending order array) in a sorted and rotated array, using binary search:
// #include<iostream>
// using namespace std;
// int findpivot(int array[], int n){
//     int s=0;
//     int e=n-1;
//     int mid=s+((e-s)/2);
//     while(s<=e){  //here, writing s<e makes more sense
//         if(array[mid]<array[0]){
//             if(array[mid]<array[mid-1] and array[mid]<array[mid+1]){
//                  return mid;
//             }
//             else{
//                 e=mid; //there is a v. strong reason why we take e=mid, and not e=mid-1.
//             }
//         }
//         else{
//             s=mid+1;
//         }
//         mid=s+((e-s)/2); 
//     }
// }
// int main(){
//     int n;
//     cout<<"enter the size of array: ";
//     cin>>n;
//     int array[n];
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//     }
//     cout<<endl;
//     cout<<"The pivot index is: "<<findpivot(array,n)<<endl;
//     return 0;
// }

// //search in rotated sorted array:
// int search(int array[], int n, int k){
//     int s=0;
//     int e=n-1;
//     int mid=s+((e-s)/2);
//     while(s<=e){
//         if(k>=array[0]){
//             if(mid<array[0]){
//                 e=mid-1;
//             }
//             else{
//                 if(array[mid]==k){
//                     return mid;
//                 }
//                 if(k>array[mid]){
//                     s=mid+1;
//                 }
//                 else{
//                     e=mid-1;
//                 }
//             }
//         }
//         else{
//             if(mid>=array[0]){
//                 s=mid+1;
//             }
//             else{
//                 if(array[mid]==k){
//                     return mid;
//                 }
//                 if(k>array[mid]){
//                     s=mid+1;
//                 }
//                 else{
//                     e=mid-1;
//                 }
//             }
//         }
//         mid=s+((e-s)/2);
//     }
//     return -1;
// }  //this function works perfectly alright
//but now, since we know the pivot index, we can write an even shorter code, which allows us to apply B.S. only on one of the lines
// int search(int array[], int n, int k){
//     int s=0;
//     int e=n-1;
//     int mid=s+((e-s)/2);
//     while(s<=e){
//         if(array[pivot] <= k <= array[n-1]){
//             //apply code of BS here
//         }
//         else{
//             //apply code of BS here
//         }
//         mid=s+((e-s)/2);
//     }
//     return -1;
// }

//Q)Compute and return the square root of an integer x:
// #include<iostream>
// #include <math.h>
// #include <stdio.h>
// using namespace std;
// int square_root(int x){   //absolutely correct code, but takes a bit more time
//     int n=x;
//     int array[n];
//     for(int i=0; i<n; i++){
//         array[i]=i+1;
//     }
//     int s=0;
//     int e=n-1;
//     int mid=s+((e-s)/2);
//     while(s<=e){
//         if((array[mid]*array[mid])<=x and (array[mid+1]*array[mid+1])>x){
//             return array[mid];
//         }
//         if((array[mid]*array[mid])<x and (array[mid+1]*array[mid+1])<x){
//             s=mid+1;  
//         }
//         if((array[mid]*array[mid])>x){
//             e=mid-1;
//         }
//         mid=s+((e-s)/2);
//     }
// }
//the faster code that was accepted on leetcode is:
// int square_root(int x){
//     int n=x;
//     int s=1;
//     int e=n;
//     int mid=s+((e-s)/2);
//     int m;
//     while(s<=e){
//         if(mid==x/mid){
//             return mid;
//         }
//         if(mid<x/mid){
//             m=mid;
//             s=mid+1;  
//         }
//         if(mid>x/mid){
//             e=mid-1;
//         }
//         mid=s+((e-s)/2);
//     }
//     return m;
//     //now, we also wish to find the decimal digits after m, ie, we wish to find out the proper sq.root of x
// }
// //if we use "long long int" in the above code, instead of using x/mid for mid*mid, then our code will be even faster
// float decimal(int x){  //brilliant job done!
//     float sr = square_root(x);
//     float ans;
//     float ans2;
//     float ans3;
//     while(sr*sr<=x){
//         ans=sr;
//         sr=sr+0.1;
//     }
//     while(ans*ans<=x){
//         ans2=ans;
//         ans=ans+0.01;
//     }
//     while(ans2*ans2<=x){
//         ans3=ans2;
//         ans2=ans2+0.001;
//     }
//     return ans3;
// }
// //below code is a much better code, for the above function:
// double decimal2(int x, int precision){
//     double sr = square_root(x);
//     for(int i=0; i<precision; i++){
//         while(sr*sr<=x){
//             sr=sr + pow(10, -(i+1));
//         }
//         sr=sr - pow(10, -(i+1));
//     }
//     return sr;
// }

// int main(){
//     int x;
//     cout<<"enter any integer: ";
//     cin>>x;
//     cout<<"the square root is: "<<decimal2(x, 3);
//     return 0; }

//**********************V.TOUGH**********************
//BOOK ALLOCATION PROBLEM:
#include<iostream>
using namespace std;
int book_allocation(int array[], int n, int m){
    if(m>n){
        return -1;
    }
    int s=0;
    int e=0;
    for(int i=0; i<n; i++){
        e=e+array[i];
    }
    int ans=-1;
    int mid=s+((e-s)/2);
    int i, sum, index;
    while(s<=e){
        index=0;
        i=0;
        while(index<=m){
            sum=0;
            while((sum<=mid) and (i<n)){
                sum=sum+array[i];
                i+=1;
            }
            i=i-1;
            index+=1;
            if(sum<=mid){
                break;
            }
        }
        if(index>m){
            s=mid+1;
        }
        if(index<=m){
            ans=mid;
            e=mid-1;
        }
        mid=s+((e-s)/2);
    }
    return ans;
}

//Another best code that was provided in the video:
// bool isPossible(vector<int> arr, int n, int m, int mid){
//     int studentCount = 1;
//     int pageSum = 0;
//     for(int i = 0; i<n; i++) {
//         if(pageSum + arr[i] <= mid) {
//             pageSum += arr[i];
//         }
//         else{
//             studentCount++;
//             if(studentCount > m || arr[i] > mid ) {
//             return false;
//             }
//             pageSum = arr[i];
//         }
//         if(studentCount > m) {
//             return false;
//         }
//     }
//     return true;
// }
// int allocateBooks(vector<int> arr, int n, int m) {
//     int s = 0;
//     int sum = 0;
//     for(int i = 0; i<n; i++){
//         sum += arr[i];
//     }
//     int e = sum;
//     int ans = -1;
//     int mid = s + (e-s)/2;
//     while(s<=e){
//         if(isPossible(arr,n,m,mid)){
//             ans = mid;
//             e = mid - 1;
//         }
//         else s = mid + 1;
//         mid = s + (e-s)/2;
//     }
//     return ans;
// }

//PAINTERS PARTITON PROBLEM:
bool isPossible(int array[], int n, int m, int time){
    int painters=0, sum, i=0;
    while(painters<=m){
        sum=0;
        while((sum<=time) and (i<n)){
            sum=sum+array[i];
            i=i+1;
        }
        i-=1;
        painters+=1;
        if(sum<=time){
            break;
        }
    }
    if(painters>m){
        return false;
    }
    else{
        return true;
    }
}
int painters_partition(int array[], int n, int m){
    if(m>n){
        return -1;
    }
    int s=0;
    int e=0;
    for(int i=0; i<n; i++){
        e=e+array[i];
    }
    int mid=s+((e-s)/2);
    int ans=-1;
    while(s<=e){
        if(isPossible(array, n, m, mid)){
            ans=mid;
            e=mid-1;
        }
        else{
            s=mid+1;
        }
        mid=s+((e-s)/2);
    }
    return ans;
}

//****************************TOUGH******************************
//AGGRESSIVE COWS PROBLEM:
bool issposs(int array[], int n, int m, int distance){
    int cowCount = 1;
    int lastPos = array[0];
    for(int i=0; i<n; i++ ){
        if(array[i]-lastPos >= distance){
            cowCount++;
            if(cowCount==m){
                return true;
            }
            lastPos = array[i];
        }
    }
    return false;
}
int min_distance(int array[], int m, int n){
    if(m>n){
        return -1;
    }
    //1st, for using this fn, we have to sort the array
    for(int i=0; i<n; i++){
        for(int j=i+1; j<n; j++){
            if(array[i]>array[j]){
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    int s=0;
    int max=array[0];
    for(int i=1; i<n; i++){
        if(array[i]>max){
            max=array[i];
        }
    }
    int e=max;
    int mid=s+((e-s)/2);
    int ans=-1;
    while(s<=e){
        if(issposs(array, n, m, mid)){
            ans=mid;
            s=mid+1;
        }
        else{
            e=mid-1;
        }
        mid=s+((e-s)/2);
    }
    return ans;
}
int main(){
    int n, m;
    cout<<"The no. of books: ";
    cin>>n;
    int array[n];
    cout<<"Enter the pages of ith book: "<<endl;
    for(int i=0; i<n; i++){
        cin>>array[i];
    }
    cout<<"No. of students: ";
    cin>>m;
    // cout<<"The required book allocation is: "<<book_allocation(array, n, m)<<endl;
    // cout<<"The minimum time required is: "<<painters_partition(array, n, m)<<endl;
    cout<<"Minimum no. of cows are: "<<min_distance(array, n, m)<<endl;
    return 0;
}

//Homework problems:

//https://www.codingninjas.com/codestudio/problems/cooking-ninjas_1164174?source=youtube&campaign=love_babbar_codestudio2&leftPanelTab=1
// bool ispossible(vector<int> &rank, int m, int time){
//     int dishes=0;
//     for(int i=0; i<rank.size(); i++){
//         int t=0;
//         int factor=1;
//         while(t<=time){
//             t=t+(rank[i]*factor);
//             factor+=1;
//             dishes+=1;
//         }
//         dishes-=1;
//         if(dishes>=m){
//             return true;
//         }
//     }
//     return false;
// }
// int minCookTime(vector<int> &rank, int m)
// {
//     int s=0;
//     int max=rank[0];
//     for(int i=0; i<rank.size(); i++){
//         if(rank[i]>max){
//             max=rank[i];
//         }
//     }
//     int b=0;
//     for(int i=1; i<=m; i++){
//         b=b+(max*i);
//     }
//     int e=10*b;
//     int ans=-1;
//     int mid=s+((e-s)/2);
//     while(s<=e){
//         if(ispossible(rank, m, mid)){
//             ans=mid;
//             e=mid-1;
//         }
//         else{
//             s=mid+1;
//         }
//         mid=s+((e-s)/2);
//     }
//     return ans;
// }

//https://www.spoj.com/problems/EKO/
bool isPossible(int array[],int n, int m, int height){
    int totalheight=0;
    for(int i=0; i<n; i++){
        if(array[i]>height){
            totalheight+=(array[i]-height);
        }
        if(totalheight>=m){
            return true;
        }
    }
    return false;
}
int max_height(int array[], int n, int m){
    int s=0;
    int max=array[0];
    for(int i=0; i<n; i++){
        if(array[i]>max){
            max= array[i];
        }
    }
    int e=max;
    int ans=-1;
    int mid=s+((e-s)/2);
    while(s<=e){
        if(isPossible(array, n, m, mid)){
            ans=mid;
            s=mid+1;
        }
        else{
            e=mid-1;
        }
        mid=s+((e-s)/2);
    }
    return ans;
}