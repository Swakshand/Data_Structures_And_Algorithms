#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/find-xor-of-numbers-from-l-to-r/1
class Solution{
    private:
    int findtillN(int n){
        if(n % 4 == 0) return n;
        if(n % 4 == 1) return 1;
        if(n % 4 == 2) return n+1;
        if(n % 4 == 3) return 0;
    }
    public:
    int findXOR(int l, int r){
        return (findtillN(l - 1) ^ findtillN(r));
    }
}; //TC:O(1) and SC:O(1)

int main(){
    return 0;
}