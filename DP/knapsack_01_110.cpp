#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/0-1-knapsack_920542?topList=love-babbar-dsa-sheet-problems&leftPanelTab=1
int solvebyrec(vector<int> &weight, vector<int> &value, int n, int capacity, int index){
	if(index==n-1){
		if(capacity >= weight[index]) return value[index];
		else return 0;
	}
	int include=0;
	if(capacity >= weight[index]){
		include=solvebyrec(weight, value, n, capacity-weight[index], index+1) + value[index];
	}
	int exclude=solvebyrec(weight, value, n, capacity, index+1);
	int ans=max(include, exclude);
	return ans;
}
int solvebymem(vector<int> &weight, vector<int> &value, int n, int capacity, int index, vector<vector<int>> &dp){
	if(index==n-1){
		if(capacity >= weight[index]) return value[index];
		else return 0;
	}
	if(dp[index][capacity] != -1) return dp[index][capacity];
	int include=0;
	if(capacity >= weight[index]){
		include=solvebymem(weight, value, n, capacity-weight[index], index+1, dp) + value[index];
	}
	int exclude=solvebymem(weight, value, n, capacity, index+1, dp);
	dp[index][capacity]=max(include, exclude);
	return dp[index][capacity];
}
int solvebytab(vector<int> &weight, vector<int> &value, int n, int capacity){
	vector<vector<int>> dp(n, vector<int>(capacity+1, -1));
	for(int w=0; w<=capacity; w++){
		if(w >= weight[n-1]) dp[n-1][w]=value[n-1];
		else dp[n-1][w]=0;
	}
	for(int index=n-2; index>=0; index--){
		for(int w=0; w<=capacity; w++){
			int include=0;
			if(w >= weight[index]){
				include=dp[index+1][w-weight[index]] + value[index];
			}
			int exclude=dp[index+1][w];
			dp[index][w]=max(include, exclude);
		}
	}
	return dp[0][capacity];
}

int solvebyspaceopt(vector<int> &weight, vector<int> &value, int n, int maxWeight){
	vector<int> prev(maxWeight+1, -1);
	vector<int> curr(maxWeight+1, -1);
	for(int w=0; w<=maxWeight; w++){
		if(w >= weight[n-1]) prev[w]=value[n-1];
		else prev[w]=0;
	}
	for(int index=n-2; index>=0; index--){
		for(int w=0; w<=maxWeight; w++){
			int include=0;
			if(w >= weight[index]){
				include=prev[w-weight[index]] + value[index];
			}
			int exclude=prev[w];
			curr[w]=max(include, exclude);
		}
		prev=curr;
	}
	return prev[maxWeight];
}
int solvebyevenmorespaceopt(vector<int> &weight, vector<int> &value, int n, int maxWeight){
	vector<int> curr(maxWeight+1, -1);
	for(int w=0; w<=maxWeight; w++){
		if(w >= weight[n-1]) curr[w]=value[n-1];
		else curr[w]=0;
	}
	for(int index=n-2; index>=0; index--){
		for(int w=maxWeight; w>=0; w--){
			int include=0;
			if(w >= weight[index]){
				include=curr[w-weight[index]] + value[index];
			}
			int exclude=curr[w];
			curr[w]=max(include, exclude);
		}
	}
	return curr[maxWeight];
}
int knapsack(vector<int> weight, vector<int> value, int n, int maxWeight){
	//int ans=solvebyrec(weight, value, n, maxWeight, 0);

	// vector<vector<int>> dp(n, vector<int>(maxWeight+1, -1));
	// int ans=solvebymem(weight, value, n, maxWeight, 0, dp);

	//int ans=solvebytab(weight, value, n, maxWeight);

	//int ans=solvebyspaceopt(weight, value, n, maxWeight);
	int ans=solvebyevenmorespaceopt(weight, value, n, maxWeight);
	return ans;
}
int main(){
    return 0;
}