#include<bits/stdc++.h>
using namespace std;
//****************************TOUGH*********************************
class Solution{  //solution of leetcode Q)78 that was written by me, and 100% faster.
private:
    vector<int> retvec(vector<int> var1){
        return vector<int>();
    }
    vector<vector<int>> subset(int nums[], int n){
        if(n==1){
            vector<vector<int>> ans;
            vector<int> n1;
            n1.push_back(nums[0]);
            ans.push_back(n1);
            n1=retvec(n1);
            ans.push_back(n1);
            return ans;
        }
        vector<vector<int>> v;
        v=subset(nums+1, n-1);
        int size=v.size();
        vector<int> n3;
        n3.push_back(nums[0]);
        v.push_back(n3);
        n3.clear();
        vector<int> a={0};
        a=retvec(a);
        for(int i=0; i<size; i++){
            if(v[i] != a){
                n3=v[i];
                n3.push_back(nums[0]);
                v.push_back(n3);
                n3.clear();
            }
        }
        return v;
    }
public:
    vector<vector<int>> subsets(vector<int>& nums){
        int *arr=new int[nums.size()];
        for(int i=0; i<nums.size(); i++){
            arr[i]=nums[i];
        }
        return subset(arr, nums.size());
        delete []arr;
    }
}; //There are 2 more approaches to solve this problem, one uses recursion and one uses iteration:

int tobinary(int n){
    int ans=0, power=1;
    while(n>0){
        int rem=n%2;
        n=n/2;
        ans=ans+(rem*power);
        power=power*10;
    }
    return ans;
}
void subsets(vector<int> v){
    int n=v.size();
    vector<vector<int>> ans;
    ans.push_back({});
    vector<int> a;
    for(int i=1; i<pow(2, n); i++){
        int bin = tobinary(i), factor=pow(10, n-1);
        for(int j=0; j<n; j++){
            int q=bin/factor;
            if(q==1){
                a.push_back(v[j]);
            }
            factor=factor/10;
            bin=bin%factor;
        }
        ans.push_back(a);
    }
    for(int i=0; i<pow(2, n); i++){
        for(int j=0; j<ans[i].size(); j++){
            cout<<ans[i][j]<<" ";
        }
        cout<<endl;
    }
}

void solve(vector<int> nums, vector<int> output, int index, vector<vector<int> >& ans) {
    if(index >= nums.size()){
        ans.push_back(output);
        return;
    }
    solve(nums, output, index+1, ans); //call for exclude
    output.push_back(nums[index]); //call for include
    solve(nums, output, index+1, ans);    
}
vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> ans;
    vector<int> output;
    int index = 0;
    solve(nums, output, index, ans);
    return ans;
} //best recursive approach.

int MaxSubarraySum(int arr[], int n){ //this problem was in CP handbook pg-31
    // int max=INT32_MIN, sum;
    // for(int i=0; i<n; i++){
    //     sum=0;
    //     for(int j=i; j<n; j++){
    //         sum=sum+arr[j];
    //         if(sum>max){
    //             max=sum;
    //         }
    //     }
    // } //this is O(n^2) solution
    // return max;

    //we can also solve this problem in O(n) time, by using Kadane's algorithm:
    int sum=0, maxi=arr[0];
    for(int i=0; i<n; i++){
        sum+=arr[i]; //step1
        if(sum>maxi){ //step2
            maxi=sum;
        }
        if(sum<0){ //step3
            sum=0;
        }
    }
    return maxi; //But, this algo works only when both +ve and -ve no.s are present in the array, if all no.s are -ve, them this approach might not work
}

//With exact similar logic, we solve the subsequences question: https://www.codingninjas.com/codestudio/problems/subsequences-of-string_985087?leftPanelTab=1
int tobinary(int n){
    int ans=0, power=1;
    while(n>0){
        int rem=n%2;
        n=n/2;
        ans=ans+(rem*power);
        power=power*10;
    }
    return ans;
}
vector<string> subsequences(string str){
	int n=str.size();
	vector<string> ans;
	string s="";
	for(int i=1; i<pow(2, n); i++){
		int bin=tobinary(i), factor=pow(10, n-1);
		for(int j=0; j<n; j++){
			int q=bin/factor;
			if(q==1){
				s=s+str[j];
			}
			bin=bin%factor;
			factor=factor/10;
		}
		ans.push_back(s);
		s.clear();
	}
	return ans;
} //but this gave TLE.

void solve(string str, string s, int index, vector<string>& ans) {
    if(index >= str.size()){
        ans.push_back(s);
        return;
    }
    solve(str, s, index+1, ans); //call for exclude
    s=s+str[index]; //call for include
    solve(str, s, index+1, ans);    
}
vector<string> subsequences(string str){
	vector<string> ans;
	string s="";
	solve(str, s, 0, ans);
	ans.erase(ans.begin());
	return ans;
} //The best recursive approach.
//Time complexity: O(2^N)
//Space complexity: O(N^2)
//where 'N' is the number of letters in the string 'STR'.
int main(){
    return 0;
}