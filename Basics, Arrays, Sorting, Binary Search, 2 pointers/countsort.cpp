//one of the fastest sorting algorithms, with O(n) TC.
//TC is directly proportional to the largest integer present in the given array
#include<bits/stdc++.h>
#include<stdlib.h>
using namespace std;
void printarray(int *arr, int n){
    for(int i=0; i<n; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}
void countsort(int * arr, int n){
    int max=INT32_MIN;
    for(int i=0; i<n; i++){
        if(arr[i]>max){
            max=arr[i];
        }
    } //So, we found the max. element of the array

    // int* count = new int[max+1];
    int* count=(int*)malloc((max+1)*sizeof(int)); //we dynamically create an array of size(max+1).
    for(int i=0; i<=max; i++){
        count[i]=0;
    } //we initialized all the elements of count array with 0

    for(int i=0; i<n; i++){
        count[arr[i]] = count[arr[i]] + 1;
    } //increment in the corresponding index in the count array

    int a=0; //counter for count array
    int b=0; //counter for main/given array
    while(a <= max){ //we iterate over the count arr
        if(count[a]==0){
            a++;
        }
        else{
            arr[b]=a;
            count[a]=count[a]-1;
            b++;
        }
    }
}
int main(){
    int array[]={9,1,4,14,4,15,6};
    int n = 7;
    printarray(array, n);
    countsort(array, n);
    printarray(array, n);
    return 0; }
//the TC of countsort is good, but it comes at the cost of extra space. Thats why this sorting algo is not used much in industry
//The exact TC of this algo is O(m+n), where n is the size of given array, and m is the maximum element of that arr. But, if no info about m is given, then TC will simply be O(n)