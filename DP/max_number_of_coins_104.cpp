#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/minimum-elements_3843091?leftPanelTab=0
//pick minimum no. of elements from an array, to reach the target
void solve(vector<int> num, int n, int target, int sum, int count, int &mini, bool &check){
    if(sum>target) return;
    if(sum==target){
        check=true;
        mini=min(mini, count);
        return;
    }
    for(int index=n-1; index>=0; index--){
        sum=sum+num[index];
        count++;
        solve(num, n, target, sum, count, mini, check);
        sum=sum-num[index];
        count--;
    }
}
int minimumElements(vector<int> &num, int x){
    if(x==0) return 0;
    int mini=INT_MAX, n=num.size();
    bool check=false;
    sort(num.begin(), num.end());
    solve(num, n, x, 0, 0, mini, check);
    if(check==false) return -1;
    return mini;
} //absolutely correct code, but gave TLE as DP was not used

int solve(vector<int> &num, int target, int n){
    if(target==0) return 0;
    if(target<0) return INT_MAX;
    int mini=INT_MAX;
    for(int i=0; i<n; i++){
        int ans=solve(num, target-num[i], n);
        if(ans != INT_MAX) mini=min(mini, ans+1);
    }
    return mini;
}
int minimumElements(vector<int> &num, int x){
    int n=num.size();
    int ans=solve(num, x, n);
    if(ans==INT_MAX) return -1;
    return ans;
} //same logic, but new way. We can apply DP on this. TC is exponential

int solve(vector<int> &num, int target, int n, vector<int> &dp){
    if(target==0) return 0;
    if(target<0) return INT_MAX;
    if(dp[target] != -1) return dp[target];
    int mini=INT_MAX;
    for(int i=0; i<n; i++){
        int ans=solve(num, target-num[i], n, dp);
        if(ans != INT_MAX) mini=min(mini, ans+1);
    }
    dp[target]=mini;
    return dp[target];
}
int minimumElements(vector<int> &num, int x){
    int n=num.size();
    vector<int> dp(x+1, -1);
    int ans=solve(num, x, n, dp);
    if(ans==INT_MAX) return -1;
    else return ans;
} //top-down dp, was accepted. TC: O(N)*target. SC:O(N)+O(N)=O(N)

int minimumElements(vector<int> &num, int x){
    vector<int> dp(x+1);
    dp[0]=0;
    for(int i=1; i<=x; i++){
        int mini=INT_MAX;
        for(int j=0; j<num.size(); j++){
            if(i-num[j]>=0 && dp[i-num[j]]!=INT_MAX) mini=min(mini, dp[i-num[j]]+1);
        }
        dp[i]=mini;
    }
    if(dp[x]==INT_MAX) return -1;
    return dp[x];
} //bottom-up DP, faster than 99% solutions. TC:O(x*N). SC:O(x)

//Space optimization is not possible here, reason is explained in video at 25 min

int main(){
    return 0;
}