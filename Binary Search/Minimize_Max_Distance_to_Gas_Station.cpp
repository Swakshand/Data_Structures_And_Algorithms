#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.naukri.com/code360/problems/minimise-max-distance_7541449?leftPanelTabValue=PROBLEM
//approach 1: Brute-Force: https://takeuforward.org/arrays/minimise-maximum-distance-between-gas-stations/

//approach 2: Better One: https://takeuforward.org/arrays/minimise-maximum-distance-between-gas-stations/

//approach 3: Binary Search:
bool isPossible(vector<int>& arr, int n, int k, double mid){
	int stations = 0;
	for(int i=1; i<n; i++){
		double dist = arr[i] - arr[i-1];
		if(dist > mid) stations += int(dist / mid);
	}
	return (stations <= k);
}
double minimiseMaxDistance(vector<int>& arr, int k){
	int n = arr.size();
	double s = 0, e = arr[n - 1] - arr[0], ans = 0;
	while(abs(e - s) > 1e-6){
		double mid = (s + e)/2;
		if(isPossible(arr, n, k, mid)){
			ans = mid;
			e = mid;
		}
		else s = mid;
	}
	return ans;
}

int main(){
    return 0;
}