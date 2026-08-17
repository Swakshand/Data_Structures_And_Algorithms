#include<bits/stdc++.h>
using namespace std;
void revstring(string& s, int i){
    if(i>=(s.length()/2)){
        return;
    }
    swap(s[i], s[s.length()-1-i]);
    i++;
    revstring(s, i);
}
bool checkpalindrome(string s, int i, int j){
    if(i>=j){
        return true;
    }
    if(s[i] != s[j]){
        return false;
    }
    else{
        i++;
        j--;
        return checkpalindrome(s, i, j);
    }
}
int apowerb(int a, int b){
    if(b==0){
        return 1;
    }
    else{
        if(b%2 == 0){
            return apowerb(a, b/2)*apowerb(a, b/2);
        }
        else{
            return a*apowerb(a, b/2)*apowerb(a, b/2);
        }
    }
}
void bubblesort(int arr[], int n){ //code of bubblesort using rec.
    if(n==0 || n==1){
        return;
    }
    for(int i=0; i<n-1; i++){
        if(arr[i]>arr[i+1]){
            swap(arr[i], arr[i+1]);
        }
    }
    bubblesort(arr, n-1); //we may/may not write 'return' here, doesn't matter, the code works fine
}
void selsort(int arr[], int n){
    if(n==0 || n==1){
        return;
    }
    int min=arr[0], min_index=0;
    for(int i=0; i<n; i++){
        if(arr[i]<min){
            min=arr[i];
            min_index=i;
        }
    }
    swap(arr[0], arr[min_index]);
    selsort(arr+1, n-1);
}
void insertionsort(int arr[], int n, int i){
    if(i==n){
        return;
    }
    int temp=arr[i];
    int j=i-1;
    for(; j>=0; j--){
        if(arr[j]>temp){
            arr[j+1]=arr[j];
        }
        else{
            break;
        }
    }
    arr[j+1]=temp;
    i++;
    insertionsort(arr, n, i);
}
int main(){
    // string s = "abcba";
    // revstring(s, 0);
    // cout<<checkpalindrome(s, 0, s.length()-1)<<endl;
    int array[7]={6,8,3,5,1,0,9};
    insertionsort(array, 7, 1);
    for(int i=0; i<7; i++){
        cout<<array[i]<<" ";
    }
    // cout<<apowerb(2,9)<<"\n";
    return 0;
}