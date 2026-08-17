#include<iostream>
using namespace std;
int main(){
    int n;
    cout<<"enter the size of array: ";
    cin>>n;
    int array[n];
    for(int i=0; i<n; i++){
        cin>>array[i]; 
    }
    int count=0;
    //code of bubble sort:
    for(int i=0; i<n-1; i++){
        for(int j=0; j<n-i-1; j++){
            if(array[j]>array[j+1]){
                swap(array[j], array[j+1]);
            }
        }
    }

    //little bit of optimization:
    // bool swaped = false;
    // for(int i=0; i<n-1; i++){
    //     for(int j=0; j<n-i-1; j++){
    //         if(array[j]>array[j+1]){
    //             swap(array[j], array[j+1]);
    //             swaped=true;
    //         }
    //     }
    //     if(swaped==false){
    //         //already sorted
    //         break;
    //     }
    // }
    return 0;
}
//use case: hm ith round me ith largest element ko uske shi jagah pe pahucha dete hain
//TC of bubblesort: O(n^2), and space comp. = O(1),ie, constant space algo
//best case TC of bublesort thus becomes O(n)(with the help of optimised code), and worst case TC remains O(n^2)
//Q)is bubblesort stable or unstable sort algo? ans-> stable(quite simple to think)
//Q)is bubblesort in-place sorting algo? ans-> 
//more about in-place sort algos on: www.youtube.com/watch?v=SCUYnQxZsPE  and  https://www.youtube.com/watch?v=x4a15I8pLLQ