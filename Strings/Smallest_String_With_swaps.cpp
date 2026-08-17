#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/smallest-string-with-swaps/description/
//approach 1: Using BFS or DFS
class Solution {
    private:
    void dfs(vector<vector<int>>& adj, vector<int>& visited, string& ans, vector<int>& v, string& s, int index){
        s.push_back(ans[index]);
        v.push_back(index);
        visited[index] = 1;
        for(auto i : adj[index]){
            if(!visited[i]) dfs(adj, visited, ans, v, s, i);
        }
    }
    void solve(vector<vector<int>>& adj, string& ans, vector<int>& visited, int index){
        string s = "";
        vector<int> v;
        dfs(adj, visited, ans, v, s, index);
        sort(v.begin(), v.end());
        sort(s.begin(), s.end());
        for(int i=0; i<v.size(); i++){
            int pos = v[i];
            ans[pos] = s[i];
        }
    }
    public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        vector<vector<int>> adj(n);
        vector<int> ispartofgraph(n, 0);
        for(int i=0; i<pairs.size(); i++){
            int u = pairs[i][0], v = pairs[i][1];
            adj[u].push_back(v);
            adj[v].push_back(u);
            ispartofgraph[u] = 1;
            ispartofgraph[v] = 1;
        }
        vector<int> visited(n, 0);
        string ans = s;
        for(int i=0; i<n; i++){
            if(ispartofgraph[i] and !visited[i]) solve(adj, ans, visited, i);
        }
        return ans;
    }
}; //written by me and accepted! TC: O(NlogN) and SC: O(N)

//approach 3: Using Disjoint Set (Union-Find algo)
class dsu{
public:
    vector<int> parent, size;
    dsu(int n){
        parent.resize(n + 1, 0);
        size.resize(n + 1, 1);
        for(int i = 0; i <= n; i++) parent[i] = i;
    }
    int findp(int u){
        if(parent[u] == u) return u;
        return parent[u] = findp(parent[u]);
    }
    void ubs(int u, int v){
        int pu = findp(u);
        int pv = findp(v);
        if(pu != pv) {
            if(size[pu] < size[pv]){
                parent[pu] = pv;
                size[pv] += size[pu];
            }
            else{
                parent[pv] = pu;
                size[pu] += size[pv];
            }
        }
    }
};
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& v) {
        int n = s.size();
        dsu d(n);
        for(int i = 0; i < v.size(); i++) d.ubs(v[i][0], v[i][1]);
        unordered_map<int, vector<int>> groups;
        for(int i = 0; i < n; i++) groups[d.findp(i)].push_back(i);
        for(auto& group : groups){
            vector<int>& indices = group.second;
            string chars = "";
            for(int idx : indices) chars += s[idx];
            sort(chars.begin(), chars.end());
            for(int i = 0; i < indices.size(); i++) s[indices[i]] = chars[i];
        }
        return s;
    }
};

int main(){
    return 0;
}