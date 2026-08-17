#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/house-robber_839733?leftPanelTab=1
pair<long long int, long long int> solve(vector<int> &nums, int index){
    pair<long long int, long long int> ans;
    if(index==0){
        ans=make_pair(nums[0], 0);
        return ans;
    }
    pair<long long int, long long int> prev=solve(nums, index-1);
    ans.first=prev.second + nums[index];
    ans.second=max(prev.first, prev.second);
    return ans;
}
long long int houseRobber(vector<int>& valueInHouse){
    int n=valueInHouse.size();
    if(n==1) return valueInHouse[0];
    vector<int> ref;
    for(int i=1; i<n; i++) ref.push_back(valueInHouse[i]);
    pair<long long int, long long int> ans1=solve(ref, n-2);
    long long int a=max(ans1.first, ans1.second);
    valueInHouse.pop_back();
    pair<long long int, long long int> ans2=solve(valueInHouse, n-2);
    long long int b=max(ans2.first, ans2.second);
    return max(a, b);
} //accepted on CN by 90% faster
//used exact same concept as in prev question. Just once excluded the first element, and once excluded the last element, and rest all concepts remain same

//In this Q, we can also use the function written in last lecture as it is, and then apply the above logic!(exact same solution)
int main(){
    return 0;
}