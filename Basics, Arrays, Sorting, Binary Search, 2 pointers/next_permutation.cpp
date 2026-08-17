#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//*************************tough*************************
//Lexicographically Next Permutation
//https://www.codingninjas.com/studio/problems/next-permutaion_893046?leftPanelTab=1
#include<bits/stdc++.h>
vector<int> nextPermutation(vector<int> &permutation, int n){
    if(permutation.size()==1){
        return permutation;
    }
    int check=0, smallest_max=INT32_MAX;
    int index, i=0;
    for(i=n-2; i>=0; i--){
        for(int j=i+1; j<n; j++){
            if(permutation[j] > permutation[i]){
                check=1;
                if(permutation[j] < smallest_max){
                    smallest_max=permutation[j];
                    index=j;
                }
            }
        }
        if(check==1) break;
    }
    if(check==0){
        sort(permutation.begin(), permutation.end());
        return permutation;
    }
    swap(permutation[i], permutation[index]);
    sort(permutation.begin()+i+1, permutation.end());
    return permutation;
} //this code written by me is logically correct, but gave TLE
//must see the correct solution of this on coding ninjas, also in the video that is provided

//solution video: https://www.youtube.com/watch?v=JDOXKqF60RQ 

int main(){
    return 0;
}