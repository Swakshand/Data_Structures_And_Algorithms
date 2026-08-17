#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/account-merge/1
//approach 1: logical code written by me, but gave wrong answers:
class DisjointSet{
    public:
    vector<int> rank, parent, size;
    DisjointSet(int n){
        rank.resize(n+1, 0);
        parent.resize(n+1);
        size.resize(n+1);
        for(int i=0; i<=n; i++){
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findUPar(int node){
        if(node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }
    void unionByRank(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(rank[ulp_u] < rank[ulp_v]){
            parent[ulp_u] = ulp_v;
        }
        else if(rank[ulp_u] > rank[ulp_v]){
            parent[ulp_v] = ulp_u;
        }
        else{
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u] < size[ulp_v]){
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else{
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
class Solution {
    public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, int> m1;
        unordered_map<int, string> m2;
        unordered_map<int, string> m3;
        int n = accounts.size(), num = 1;
        for(int i=0; i<n; i++){
            for(int j=1; j<accounts[i].size(); j++){
                if(m1[accounts[i][j]] == 0){
                    m1[accounts[i][j]] = num;
                    m2[num] = accounts[i][j];
                    m3[num] = accounts[i][0];
                    num++;
                }
            }
        }
        DisjointSet ds(m1.size());
        for(int i=0; i<n; i++){
            for(int j=1; j<accounts[i].size()-1; j++){
                ds.unionByRank(m1[accounts[i][j]], m1[accounts[i][j+1]]);
            }
        }
        map<int, set<string>> m4;
        for(int i=1; i<ds.parent.size(); i++) m4[ds.parent[i]].insert(m2[i]);
        vector<vector<string>> ans;
        for(auto i : m4){
            vector<string> v;
            string name = m3[i.first];
            v.push_back(name);
            for(auto j : i.second) v.push_back(j);
            ans.push_back(v);
        }
        return ans;
    }
};

//approach 2: explained by striver:
class DisjointSet{
    public:
    vector<int> rank, parent, size;
    DisjointSet(int n){
        rank.resize(n+1, 0);
        parent.resize(n+1);
        size.resize(n+1);
        for(int i=0; i<=n; i++){
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findUPar(int node){
        if(node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }
    void unionByRank(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(rank[ulp_u] < rank[ulp_v]){
            parent[ulp_u] = ulp_v;
        }
        else if(rank[ulp_u] > rank[ulp_v]){
            parent[ulp_v] = ulp_u;
        }
        else{
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u] < size[ulp_v]){
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else{
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
class Solution {
    public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        DisjointSet ds(n);
        map<string, int> mp;
        for(int i=0; i<n; i++){
            for(int j=1; j<accounts[i].size(); j++){
                string mail = accounts[i][j];
                if(mp.find(mail) != mp.end()) ds.unionByRank(i, mp[mail]);
                else mp[mail] = i;
            }
        }
        map<int, set<string>> store;
        for(auto i : mp){
            string mail = i.first;
            int maabaap = ds.findUPar(i.second);
            store[maabaap].insert(mail);
        }
        vector<vector<string>> ans;
        for(auto i : store){
            vector<string> v;
            string name = accounts[i.first][0];
            v.push_back(name);
            for(auto j : i.second) v.push_back(j);
            ans.push_back(v);
        }
        return ans;
    }
}; //VVI concept and approach.

int main(){
    return 0;
}