#include<bits/stdc++.h>
using namespace std;
//Leetcode Q)17: https://leetcode.com/problems/letter-combinations-of-a-phone-number/ .This Q) is asked a lot in DE Shaw and other big companies
class Solution{
private:
    void solve(string digit, string s, vector<string> &ans, int index, vector<string> ref){
        int n=digit.length();
        if(index>=n){
            ans.push_back(s);
            return;
        }
        int m= digit[index] - '0';
        string str=ref[m];
        for(int i=0; i<str.length(); i++){
            s.push_back(str[i]);
            solve(digit, s, ans, index+1, ref);
            s.pop_back();
        }
    }
public:
    vector<string> letterCombinations(string digits){
        vector<string> ans;
        if(digits.length() == 0){
            return ans;
        }
        vector<string> ref;
        ref.push_back({});
        ref.push_back({});
        ref.push_back("abc");
        ref.push_back("def");
        ref.push_back("ghi");
        ref.push_back("jkl");
        ref.push_back("mno");
        ref.push_back("pqrs");
        ref.push_back("tuv");
        ref.push_back("wxyz");
        string s="";
        solve(digits, s, ans, 0, ref);
        return ans;
    }
}; //soln. written by me, beats 10% of solutions.


void print(int arr[], int n){
    for(int i=0; i<n; i++){
        cout<<arr[i]<<" ";
    }
    cout<<"\n";
}
// void merge(int * arr, int s, int e){
//     int mid=s+((e-s)/2);
//     int *a=new int[e-s+1];
//     int i=s, j=mid+1, k=0;
//     while((i<=mid) and (j<=e)){
//         if(arr[i] < arr[j]){
//             a[k]=arr[i];
//             i++;
//             k++;
//         }
//         else{
//             a[k]=arr[j];
//             j++;
//             k++;
//         }
//     }
//     while(i<=mid){
//         a[k]=arr[i];
//         k++;
//         i++;
//     }
//     while(j<=e){
//         a[k]=arr[j];
//         k++;
//         j++;
//     }
//     int m=0;
//     for(int i=s; i<=e; i++){
//         arr[i]=a[m++];
//     }
//     delete []a;
// }
long long merge(int * arr, int s, int e){
    long long inv;
    int mid=s+((e-s)/2);
    int len1=mid-s+1;
    int len2=e-mid;
    int* first=new int[len1];
    int* second=new int[len2];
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
    while((i<len1) and (j<len2)){
        if(first[i] < second[j]){
            arr[mainarrayindex++]=first[i++];
        }
        else{
            inv+=len1-i;
            arr[mainarrayindex++]=second[j++];
        }
    }
    while(i<len1){
        arr[mainarrayindex++]=first[i++];
    }
    while(j<len2){
        arr[mainarrayindex++]=second[j++];
    }
    delete []first;
    delete []second;
    return inv;
}
long long mergesort(int * arr, int s, int e){
    long long inv=0;
    if(s < e){
        int mid=s+((e-s)/2);
        inv+=mergesort(arr, s, mid);
        inv+=mergesort(arr, mid+1, e);
        inv+=merge(arr, s, e);
    }
    return inv;
}

//the best code of inv. count problem is:
int merge(vector<int> &arr, int low, int mid, int high) {
    vector<int> temp; // temporary array
    int left = low;      // starting index of left half of arr
    int right = mid + 1;   // starting index of right half of arr
    //Modification 1: cnt variable to count the pairs:
    int cnt = 0;
    //storing elements in the temporary array in a sorted manner//
    while (left <= mid && right <= high) {
        if (arr[left] <= arr[right]) {
            temp.push_back(arr[left]);
            left++;
        }
        else {
            temp.push_back(arr[right]);
            cnt += (mid - left + 1); //Modification 2
            right++;
        }
    }
    // if elements on the left half are still left //
    while (left <= mid) {
        temp.push_back(arr[left]);
        left++;
    }
    //  if elements on the right half are still left //
    while (right <= high) {
        temp.push_back(arr[right]);
        right++;
    }
    // transfering all elements from temporary to arr //
    for (int i = low; i <= high; i++) {
        arr[i] = temp[i - low];
    }
    return cnt; // Modification 3
}
int mergeSort(vector<int> &arr, int low, int high) {
    int cnt = 0;
    if (low >= high) return cnt;
    int mid = (low + high) / 2 ;
    cnt += mergeSort(arr, low, mid);  // left half
    cnt += mergeSort(arr, mid + 1, high); // right half
    cnt += merge(arr, low, mid, high);  // merging sorted halves
    return cnt;
}
int numberOfInversions(vector<int>&a, int n) {
    // Count the number of pairs:
    return mergeSort(a, 0, n - 1);
}

void toh(int N, int src_rod, int dest_rod, int help_rod){
    if(N==1){
        cout<<src_rod<<" to "<<dest_rod<<"\n";
        return;
    }
    toh(N-1, src_rod, help_rod, dest_rod);
    cout<<src_rod<<" to "<<dest_rod<<"\n";
    toh(N-1, help_rod, dest_rod, src_rod);
}
void towerOfHanoi(int n){
    return toh(n, 1, 3, 2);
}

int main(){
    // int array[8]={3, 5, 6, 9, 1, 2, 7, 8};
    // print(array, 8);
    // cout<<mergesort(array, 0, 7)<<"\n";
    // print(array, 8);
    towerOfHanoi(3);
    return 0;
}