#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.naukri.com/code360/problems/kth-missing-element_893215?leftPanelTabValue=PROBLEM
//approach 1: Brute-Force 1:
int missingK(vector < int > vec, int n, int k) {
    for (int i = 0; i < n; i++) {
        if (vec[i] <= k) k++; //shifting k
        else break;
    }
    return k;
}

//approach 2: Brute-Force 2:
int missingK(vector<int> vec, int n, int k){
    int prev = 0;
    for(int i=0; i<n; i++){
        k -= (vec[i] - prev - 1);
        if(k == 0) return (vec[i] - 1);
        else if(k > 0) prev = vec[i];
        else return (vec[i] - 1 + k);
    }
    return (vec[n-1] + k);
} //accepted. TC: O(N) and SC: O(1)

//approach 3: BS:
int missingK(vector < int > vec, int n, int k) {
    int s = 0, e = n - 1;
    while(s <= e){
        int mid = (s + e)/2;
        int missing = vec[mid] - (mid + 1);
        if(missing < k) s = mid + 1;
        else e = mid - 1;
    }
    return (k + e + 1);
} //TC: O(logN)

int main(){
    return 0;
}