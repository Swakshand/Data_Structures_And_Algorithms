//                        SORTING ALGORITHMS(v. simple code):
#include<iostream>
using namespace std;
void selsort(int array[], int n){
    for(int i=0; i<n-1; i++){
        int min_index;
        int min = array[i];
        for(int j=i; j<n; j++){
            if(array[j]<=min){
                min=array[j];
                min_index=j;
            }
        }
        swap(array[i], array[min_index]);
    }
}
int main(){
    int n;
    cout<<"enter the  size of array: ";
    cin>>n;
    int array[n];
    for(int i=0; i<n; i++){
        cin>>array[n];
    }
    selsort(array, n);
    cout<<endl;
    return 0;
}

//space complexity of selsort: we dont use/create any extra space under the fn selsort. so its SC is O(1).
//TC of selsort: O(n^2). easy to tell this.
//best case TC and worst case TC will be same here(=O(n^2)), as in any case, we have to do the same no. of comparisions
//use case of selsort: TC of selsort is more, and SC of selsort is less, so we use selsort in arrays/lists/vectors
//of small sizes, where there are memory constraints & memory req. is less.

//what are stable and unstable sorting algorithms? ans-> duplicate elements ka jo order unsorted array me hai, agr whi order sorted array 
//me bhi ho, then the sorting algorithm is stable, otherwise unstable
//Q)is selsort stable or unstable algo? ans-> it is stable, acc to me(dry run and tested).