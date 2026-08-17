//there is a variant of mergesort which is asked in online tests, called count inversion
//Merge sort is the fastest sosrting algo studies till now.
#include<bits/stdc++.h>
using namespace std;
void merge(int *arr, int s, int e){
    int mid=s+((e-s)/2);
    int len1=mid-s+1;
    int len2=e-mid;
    int *first=new int[len1];
    int *second=new int[len2];
    int mainarrayindex=s;
    for(int i=0; i<len1; i++){
        first[i]=arr[mainarrayindex++];
    }
    mainarrayindex=mid+1;
    for(int i=0; i<len2; i++){
        second[i]=arr[mainarrayindex++];
    }
    int i=0, j=0;
    mainarrayindex=s;
    while(i<len1 and j<len2){
        if(first[i]<second[j]){
            arr[mainarrayindex]=first[i];
            i++;
            mainarrayindex++;
        }
        else{
            arr[mainarrayindex]=second[j];
            j++;
            mainarrayindex++;
        }
    }
    while(i<len1){
        arr[mainarrayindex]=first[i];
        i++;
        mainarrayindex++;
    }
    while(j<len2){
        arr[mainarrayindex++]=second[j++];
    }
    delete []first;
    delete []second; //because if we allocate mem dynamically at runtime, we must free the mem after our code is completed, to avoid mem leak
} //The space comp. of this algo is: O(n), as we have created a new array of the exact same size as prev array, at each step of recursion. But we also detele the allocated space afterwards, so there is no problem
//find the TC of the above algo is: O(n *logn). Find the reason behind this on your own.
//Read application and drawbacks & other imp things from: https://www.geeksforgeeks.org/merge-sort/

void merge(int * arr, int s, int e){
    int mid=s+((e-s)/2);
    int *a=new int[e-s+1];
    int i=s, j=mid+1, k=0;
    while((i<=mid) and (j<=e)){
        if(arr[i] < arr[j]){
            a[k]=arr[i];
            i++;
            k++;
        }
        else{
            a[k]=arr[j];
            j++;
            k++;
        }
    }
    while(i<=mid){
        a[k]=arr[i];
        k++;
        i++;
    }
    while(j<=e){
        a[k]=arr[j];
        k++;
        j++;
    }
    int m=0;
    for(int i=s; i<=e; i++){
        arr[i]=a[m++];
    }
    delete []a;
} //this merge function is written using indexes, a similar approach.

void mergesort(int *arr, int s, int e){
    if(s>=e){
        return;
    }
    int mid=s+((e-s)/2);
    mergesort(arr, s, mid);
    mergesort(arr, mid+1, e);
    merge(arr, s, e);
    return;
}
int main(){
    int arr[7]={38, 27, 43, 3, 9, 87, 10};
    mergesort(arr, 0, 6);
    for(int i=0; i<7; i++){
        cout<<arr[i]<<" ";
    }
    cout<<"\n";
    return 0;
}