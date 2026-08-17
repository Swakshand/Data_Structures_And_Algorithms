#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/cut-into-segments_1214651?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
//cut into max segments possible
void solve(vector<int> v, int n, int count, int &maxi){
	if(n<0) return;
	if(n==0){
		maxi=max(maxi, count);
		return;
	}
	count++;
	for(int i=0; i<3; i++){
		solve(v, n-v[i], count, maxi);
	}
}
int cutSegments(int n, int x, int y, int z){
	int maxi=INT_MIN;
	vector<int> v(3, 0);
	v[0]=x;
	v[1]=y;
	v[2]=z;
	sort(v.begin(), v.end());
	if(n<v[0]) return 0;
	if(n==v[0]) return 1;
	solve(v, n, 0, maxi);
	if(maxi==INT_MIN) return 0;
	return maxi;
} //gave TLE as expected

//as discussed in the video:
int solvebyrec(int length, int x, int y, int z){
	if(length<0) return INT_MIN;
	if(length==0) return 0;
	int ans1=solvebyrec(length-x,x,y,z);
	int ans2=solvebyrec(length-y,x,y,z);
	int ans3=solvebyrec(length-z,x,y,z);
	int ans=max(ans1, max(ans2, ans3)) + 1;
	return ans;
} //exponential TC
int solvebymem(int length, int x, int y, int z, vector<int> &dp){
	if(length<0) return INT_MIN;
	if(length==0) return 0;
	if(dp[length]!=-1) return dp[length];
	int ans1=solvebymem(length-x,x,y,z,dp);
	int ans2=solvebymem(length-y,x,y,z,dp);
	int ans3=solvebymem(length-z,x,y,z,dp);
	int ans=max(ans1, max(ans2, ans3)) + 1;
	dp[length]=ans;
	return dp[length];
} //faster than 100%. worst case TC: O(N). SC: O(N)+O(N)
int solvebytab(int n, int x, int y, int z){
	vector<int> dp(n+1, INT_MIN);
	dp[0]=0;
	for(int i=1; i<=n; i++){
		int ans1=INT_MIN, ans2=INT_MIN, ans3=INT_MIN;
		if((i-x)>=0) ans1=dp[i-x];
		if((i-y)>=0) ans2=dp[i-y];
		if((i-z)>=0) ans3=dp[i-z];
		dp[i]=max(ans1, max(ans2, ans3)) + 1;
	}
	return dp[n];
} //worst case TC: O(N). SC: O(N)
//space optimization is not possible
int cutSegments(int n, int x, int y, int z){
	//int ans=solvebyrec(n, x, y, z);
	//if(ans<0) return 0;
	//vector<int> dp(n+1, -1);
	//int ans=solvebymem(n,x,y,z,dp);
	int ans=solvebytab(n,x,y,z);
	if(ans<0) return 0;
	return ans;
}
int main(){
    return 0;
}