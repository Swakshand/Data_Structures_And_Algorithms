#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.naukri.com/code360/problems/smallest-divisor-with-the-given-limit_1755882?leftPanelTabValue=PROBLEM
//approach 1: Brute-Force:

//approach 2: BS
int find(vector<int>& v, int n, int mid){
	int ans = 0;
	for(int i=0; i<n; i++){
		int q = v[i]/mid, r = v[i] % mid;
		if(r == 0) ans += q;
		else ans += (q + 1);
	}
	return ans;
}
int smallestDivisor(vector<int>& arr, int limit){
	int n = arr.size();
	int s = 1, e = *max_element(arr.begin(), arr.end()), ans = -1;
	while(s <= e){
		int mid = (s + e)/2;
		int num = find(arr, n, mid);
		if(num <= limit){
			ans = mid;
			e = mid - 1;
		}
		else s = mid + 1;
	}
	return ans;
}

int main(){
    return 0;
}