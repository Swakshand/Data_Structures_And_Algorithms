#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://practice.geeksforgeeks.org/problems/tower-of-hanoi-1587115621/1
class Solution{
    public:
    void solve(int n, int from, int to, int via, long long &ans, vector<int> v){
        if(n==1){
            cout<<"move disk "<<v[0]<<" from rod "<<from<<" to rod "<<to<<endl;
            ans++;
            return;
        }
        int disk=v.back();
        v.pop_back();
        solve(n-1, from, via, to, ans, v);
        vector<int> vv;
        vv.push_back(disk);
        solve(1, from, to, via, ans, vv);
        solve(n-1, via, to, from, ans, v);
    }
    long long toh(int N, int from, int to, int aux){
        long long ans=0;
        vector<int> v;
        for(int i=1; i<=N; i++) v.push_back(i);
        solve(N,1,3,2,ans,v);
        return ans;
    }
}; //accepted on GFG on attempt 2
int main(){
    return 0;
}