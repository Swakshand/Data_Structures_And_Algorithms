#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/number-of-ways_3755252?leftPanelTab=0
int solvebyrec(vector<int> &num, int target){
    if(target==0) return 1;
    if(target < 0) return -1;
    int ans=0;
    for(int i=0; i<num.size(); i++){
        int count=solvebyrec(num, target-num[i]);
        if(count > 0) ans+=count;
    }
    return ans;
} //TC is exponential
int solvebymem(vector<int> &num, int target, vector<int> &dp){
    if(target==0) return 1;
    if(target < 0) return -1;
    if(dp[target] != -1) return dp[target];
    int ans=0;
    for(int i=0; i<num.size(); i++){
        int count=solvebymem(num, target-num[i], dp);
        if(count > 0) ans+=count;
    }
    dp[target]=ans;
    return dp[target];
} //TC is O(target)
int solvebytab(vector<int> &num, int target){
    vector<int> dp(target+1, -1);
    dp[0]=1;
    for(int i=1; i<=target; i++){
        int ans=0;
        for(int j=0; j<num.size(); j++){
            if(i - num[j] >= 0) ans+=dp[i - num[j]];
        }
        dp[i]=ans;
    }
    return dp[target];
} //TC is O(target*n)
//space optimization is not possible
int findWays(vector<int> &num, int tar){
    //int ans=solvebyrec(num, tar);

    //vector<int> dp(tar+1, -1);
    //int ans=solvebymem(num, tar, dp);

    int ans=solvebytab(num, tar);
    return ans;
}
int main(){
    return 0;
}