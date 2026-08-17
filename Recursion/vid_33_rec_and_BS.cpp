#include<bits/stdc++.h>
using namespace std;
//we make a function which tells whether a given array is sorted or not
bool isSorted(int arr[], int n){
    if(n==1){
        if(arr[1]>=arr[0]){
            return true;
        }
        else{
            return false;
        }
    }
    if(arr[n-1] < arr[n-2]){
        return false;
    }
    else{
        return (true and isSorted(arr, n-1));
    } //absolutely correct code

    //but more logically correct code that was explained in video:
    // //base case
    // if(n==0 or n==1){
    //     return true;
    // }
    // if(arr[0] > arr[1]){
    //     return false;
    // }
    // else{
    //     return isSorted(arr+1, n-1);
    // }
}
bool linearsearch(int arr[], int n, int key){
    if(n==0){
        return false;
    }
    if(arr[0]==key){
        return true;
    }
    else{
        return linearsearch(arr+1, n-1, key);
    }
}
bool binarysearch(int arr[], int s, int e, int key){
    if(s>e){
        return false;
    }
    int mid=s+((e-s)/2);
    if(arr[mid]==key){
        return true;
    }
    if(arr[mid] < key){
        return binarysearch(arr, mid+1, e, key);
    }
    else{
        return binarysearch(arr, s, mid-1, key);
    }
}
void saydigits(int n){
    string array[10]={"zero","one","two","three","four","five","six","seven","eight","nine"};
    if(n == 0){
        return;
    }
    int rem=n%10;
    n=n/10;
    saydigits(n);
    cout<<array[rem]<<"\n";
    return;
}
int getsum(int arr[], int n){
    if(n==1){
        return arr[0];
    }
    return arr[0]+getsum(arr+1, n-1);
}
int main(){
    int array[6]={1,2,3,4,5,6};
    // cout<<isSorted(array, 9)<<"\n";
    // cout<<linearsearch(array, 9, 6)<<"\n";
    // cout<<binarysearch(array, 0, 8, 7)<<"\n";
    cout<<getsum(array, 6)<<"\n";
    return 0;
}