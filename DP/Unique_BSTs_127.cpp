#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/unique-binary-search-trees/
vector<int> dp(20, -1);
class Solution{
    public:
    int numTrees(int n){
        if(n == 0) return 1;
        if(dp[n] != -1) return dp[n];
        int ans = 0;
        for(int i=1; i<=n; i++){
            int leftans = numTrees(i-1);
            int rightans = numTrees(n-i);
            ans += (leftans * rightans);
        }
        return dp[n] = ans;
    }
}; //better than 100%.

//Also see the tabulation approach of this question as explained in video. 1st try yourself!
//best approach is to solve using Catalan numbers: Nth catalan No. is the no. of structurally unique BSTs that can be formed using 
//N nodes. Cn = ((2n)! / ((n-1)! * n!)).

int main(){
    return 0;
}