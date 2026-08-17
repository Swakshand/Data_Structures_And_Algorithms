//we can apply binary search only on arrays that are monotonically sorted
//here also, we must remember that at ant pt. of time, any int value should not excedd INT_MAX. here, if start= 2^31 - 1, and end= 2^31 - 1, then the value of start+end would exceed INT_MAX, & our test case will be wrong
//the TC of binary array is: O(logn)
//code for binary serach is:
// #include<iostream>
// using namespace std;

// int binary_search(int array[], int n, int key){
//     int start=0;
//     int end=n-1;
//     while(start<=end){
//         int mid=(start+end)/2;  //here, we can write mid=(s + ((e-s)/2)); or mid=(s - ((s-e)/2)); to avoid the problem mentioned in line no.2
//         if(array[mid]==key){
//             return mid;
//         }
//         if(key>array[mid]){
//             start=mid+1;
//         }
//         if(key<array[mid]){
//             end=mid-1;
//         }
//     }
//     return -1;
// }
// int main(){
//     int n, key;
//     cout<<"enter the size of array: ";
//     cin>>n;
//     int array[n];
//     cout<<"enter the array elements: "<<endl;
//     for(int i=0; i<n; i++){
//         cin>>array[i];
//         cout<<endl;
//     }
//     cout<<"enter the element to be searched: ";
//     cin>>key;
//     cout<<binary_search(array, n, key)<<endl;
//     return 0;
// }

//Problems based on binary search:
//************************tough****************************
//Q) print the first and last occurance of an element in a sorted array, and
//TO FIND PEAK INDEX IN A MOUNTAIN ARRAY
#include<bits/stdc++.h>
using namespace std;
int last_occ(vector<int>& arr, int n, int k){
    int s=0, e=n-1;
    int mid=s+((e-s)/2);
    while(s<=e){
        if(arr[mid]==k){
            if((arr[mid+1]==k) && (mid+1 <= n-1)){
                s=mid+1;
            }
            else{
                return mid;
            }
        }
        else if(arr[mid]<k){
            s=mid+1;
        }
        else{
            e=mid-1;
        }
        mid=s+((e-s)/2);
    }
    return -1;
}
int first_occ(vector<int>& arr, int n, int k){
    int s=0, e=n-1;
    int mid=s+((e-s)/2);
    while(s<=e){
        if(arr[mid]==k){
            if((arr[mid-1]==k) && (mid-1 >= 0)){
                e=mid-1;
            }
            else{
                return mid;
            }
        }
        else if(arr[mid]<k){
            s=mid+1;
        }
        else{
            e=mid-1;
        }
        mid=s+((e-s)/2);
    }
    return -1;
}
pair<int, int> firstAndLastPosition(vector<int>& arr, int n, int k){
    pair<int, int> ans;
    ans.first=first_occ(arr, n, k);
    ans.second=last_occ(arr, n, k);
    return ans;
}

//to find peak index in a mountain array:
int peakindex(int array[], int n){
    int s=0;
    int e=n-1;
    while(s<=e){
        int mid=s+((e-s)/2);
        if((array[mid]>array[mid-1]) and (array[mid]>array[mid+1])){
            return mid;
        }
        if((array[mid]>array[mid-1]) and (array[mid]<array[mid+1])){
            s=mid;
            // S=mid+1; //more accurate and faster
        }
        if((array[mid]<array[mid-1]) and (array[mid]>array[mid+1])){
            e=mid;
        }
    }
    return -1;  
}
int find_pivot(vector<int> v) {
	int s = 0, e = v.size() - 1;
	int mid=(s + e) / 2;
	while (s < e){
		if(v[mid] < v[mid+1]) s=mid+1;
    	else e = mid;
		mid = (s + e) / 2;
	}
	return s;
} //most optimal code
int main(){
    int n, key;
    cout<<"enter the size of array: ";
    cin>>n;
    int array[n];
    cout<<"enter the array elements: "<<endl;
    for(int i=0; i<n; i++){
        cin>>array[i];
        cout<<endl;
    }
    // cout<<"enter the element to be searched: ";
    // cin>>key;
    // cout<<first_occ(array,n,key)<<"  "<<last_occ(array,n,key)<<endl;
    cout<<"The peak index is: "<<peakindex(array, n)<<endl;
    return 0;  }

//if we want to give/store 2 values in one variable, we can do it by using "pair". eg:
// pair<int , int> p;
// p.first=6;
// p.second=7;  //here, variable name is p, and 2 values are stored in it.