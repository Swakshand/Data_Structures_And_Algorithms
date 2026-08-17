//Recursion: When a fn. calls itself directly/indirectly. Indirect rec. means fn.A calls fn.B, and in the body of fn.B, it dubara called fn.A
#include<bits/stdc++.h>
using namespace std;
int powerof2(int n){
    if(n==0){
        return 1;
    }
    else{
        return 2*powerof2(n-1);
    }
}
//when stack gets overflowed, we get segmentation fault. if there is no base case in rec, stack will get overflowed due to continuous recursive fn. calls
void rev_counting(int n){ // to print 5,4,3,2,1. This is tail rec.
    if(n==0){
        return;
    }
    cout<<n<<endl;
    rev_counting(n-1);
}
void counting(int n){ //to print 1,2,3,4,5. This is head recursion
    if(n==0){
        return;
    }
    counting(n-1);
    cout<<n<<"\n";
}
bool checkifsorted(int arr[], int n){ //return true if the given array is sorted, else false
    int m=n-1;
    if(m==0){
        return true;
    }
    if(arr[m]>=arr[m-1]){
        checkifsorted(arr, n-1);
    }
    if(arr[m] < arr[m-1]){
        return false;
    }
} //dont know why this function is not working
int main(){
    // cout<<powerof2(5)<<"\n";
    // rev_counting(8);
    // counting(6);
    int array[7]={1,2,3,4,5,6,7};
    cout<<checkifsorted(array, 7)<<endl;
    return 0;
}