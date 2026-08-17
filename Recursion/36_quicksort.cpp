//Quicksort is preferred over mergesort for sorting arrays. Why? ans hidden in article tagged below
//many a times this algo is asked by the interviewer, and the students are unable to code this/explain the logic. VVI algo
#include<bits/stdc++.h>
using namespace std;
//bascally quicksort is a 2step process,
//in this algo, we first place an element to ts right position,ie, position where that element would be, when the array is sorted.
//So, all the element to the left of that element must be smaller than it, and all the elements to the roght of that element must be larger. this is called partitioning
//so, 1st step is placing the first element to its right pos, and the 2nd step is the sorting using recursive call.

int partition(int *arr, int s, int e){
    int pivot=arr[s], count=0; //remember here, pivot is arr[s] and not arr[0]
    for(int i=s+1; i<=e; i++){
        if(arr[i]<pivot){
            count+=1;
        }
    }
    swap(arr[s], arr[s+count]);
    int i=s, j=e;
    while(i<(s+count) and j>(s+count)){
        if((arr[i]>pivot) and (arr[j]<pivot)){
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
        if(arr[i]<pivot){
            i++;
        }
        if(arr[j]>pivot){
            j--;
        }
    }
    return (s+count);
} //works perfectly alright

int partition( int arr[], int s, int e) {
    int pivot = arr[s];
    int cnt = 0;
    for(int i = s+1; i<=e; i++){
        if(arr[i] <=pivot) {
            cnt++;
        }
    }
    //place pivot at right position
    int pivotIndex = s + cnt;
    swap(arr[pivotIndex], arr[s]);
    int i = s, j = e;
    while(i < pivotIndex && j > pivotIndex) {
        while(arr[i] <= pivot){
            i++;
        }
        while(arr[j] > pivot){
            j--;
        }
        if(i < pivotIndex && j > pivotIndex) {
            swap(arr[i++], arr[j--]);
        }
    }
    return pivotIndex;
} //this is the code provided in video, exact same logic.
void quicksort(int *arr, int s, int e){
    if(s>=e){ //ie, if there are 0 or 1 element in the arr, then it is already sorted
        return;
    }
    int p=partition(arr, s, e);
    quicksort(arr, s, p-1);
    quicksort(arr, p+1, e);
}
int main(){
    int arr[5]={2,3,1,5,4};
    quicksort(arr, 0, 4);
    for(int i=0; i<5; i++){
        cout<<arr[i]<<" ";
    }
    cout<<"\n";
    return 0; }
//Q) Is quicksort an in-place sorting algo? Is it a stable sorting algo?
//More about quicksort in article: https://www.geeksforgeeks.org/quick-sort/
//TC of quicksort for best case & avg case: O(n*logn) and in worst case, the complexity of quicksort is O(n^2), (n is size of arr). and SC is:O(n), for all cases. How?
//The best case SC of quicksort is O(logn), as the height of rec. stack tree will be logn, and worst case SC is O(n), as the height of rec. stack tree will be n
//It is not a stable sort, meaning that if two elements have the same key, their relative order will not be preserved in the sorted output in case of quick sort, because here we are swapping elements according to the pivot’s position (without considering their original positions).
//The best case TC of quicksort is when we assume that partitioning is alw done at the middle. In this case TC is O(nlogn), with base of log as 2. The best video for understanding TC and SC: https://www.youtube.com/watch?v=-qOVVRIZzao