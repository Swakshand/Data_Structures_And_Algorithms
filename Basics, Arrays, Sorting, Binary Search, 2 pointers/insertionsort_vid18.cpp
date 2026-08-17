#include<iostream>
using namespace std;
void insertion_sort(int arr[], int n){
//     bool check=0;
//     for(int i=1; i<n; i++){
//         for(int j=i-1; j>=0; j--){
//             if(arr[i]>=arr[j]){
//                 check=1;
//                 int temp=arr[i];
//                 for(int k=i-1; k>=(j+1); k--){
//                     int t=arr[k+1];
//                     arr[k+1]=arr[k];
//                     arr[k]=t;
//                 }
//                 arr[j+1]=temp;
//             }
//             // break;
//         }
//         if(check==0){
//             int temp2=arr[i];
//             for (int k = i - 1; k >= 0; k--) {
//                 int t2 = arr[k + 1];
//                 arr[k + 1] = arr[k];
//                 arr[k] = t2;
//             }
//             arr[0] = temp2;
//         }
//     } //the above code is written by me, but unfortunately it doesn't work.

//the code suggested in the video:
    for(int i = 1; i<n; i++) {
        int temp = arr[i];
        int j = i-1;
        for(; j>=0; j--) {
            if(arr[j] > temp) {
                arr[j+1] = arr[j];
            }
            else {
                break;
            }
        }
        arr[j+1] = temp;
    }
}
int main(){
    int n;
    cin>>n;
    int array[n];
    for(int i=0; i<n; i++){
        cin>>array[i];
    }
    insertion_sort(array, n);
    for(int i=0; i<n; i++){
        cout<<array[i]<<" ";
    }
    return 0;
}

//why use insertion sort? ans-> its a v. good and adaptable algorithm. no need to compare with all the elements of the array, unlike previous algos
//gives better results when applied on small size arrays/vectors, and on arrays which are partially sorted.  
//it is a stable algo.  read what is adaptable algorithm
//TC = O(n^2), and SC = O(1)
//adaptable algo: there are 3 cases of TC for each sorting algo: best case, worst case, and avg case. if the TC of all 3 cases are of the same order, then the sorting algo isn't adaptable.
//but, if the TC of at least ant 2 cases are diff, then the algo is adaptable
//best case (ie, when array is already sorted) TC=O(n), and worst case(when array is reverse sorted) TC= O(n^2). so, this algo is adaptable.

//we have covered 3 sort algos so far, and there are 3 more: heap sort, quick sort, and merge sort. Explore these on your own