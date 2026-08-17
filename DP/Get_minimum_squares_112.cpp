#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://practice.geeksforgeeks.org/problems/get-minimum-squares0538/1
class Solution{
    private:
    int solvebyrec(int n){
        if(n==0) return 0;
        int num=pow(n, 0.5);
        int mini=INT_MAX;
        for(int i=1; i<=num; i++){
            int ans=solvebyrec(n-(i*i))+1;
            mini=min(mini, ans);
        }
        return mini;
    } //TC is exponential!
    int solvebymem(int n, vector<int> &dp){
        if(n==0) return 0;
        if(dp[n]!=-1) return dp[n];
        int num=pow(n, 0.5);
        int mini=INT_MAX;
        for(int i=1; i<=num; i++){
            int ans=solvebymem(n-(i*i), dp)+1;
            mini=min(mini, ans);
        }
        dp[n]=mini;
        return dp[n];
    } //TC is almost O(N)
    int solvebytab(int n){
        vector<int> dp(n+1, -1);
        dp[0]=0;
        for(int i=1; i<=n; i++){
            int num=pow(i, 0.5);
            int mini=INT_MAX;
            for(int j=1; j<=num; j++){
                int ans=dp[i-(j*j)]+1;
                mini=min(mini, ans);
            }
            dp[i]=mini;
        }
        return dp[n];
    } //TC is O(N * (root1+root2+root3+.......+rootN))
    //space optimization not possible
	public:
	int MinSquares(int n){
	    //int ans=solvebyrec(n);
	    
	    //vector<int> dp(n+1, -1);
	    //int ans=solvebymem(n, dp);
	    
	    int ans=solvebytab(n);
        return ans;
	}
};
int main(){
    return 0;
}