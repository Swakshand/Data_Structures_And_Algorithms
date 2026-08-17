#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/alien-dictionary/1
class Solution{
    public:
    string findOrder(string dict[], int n, int k){
        unordered_map<char, vector<char>> adj;
        unordered_map<char, vector<string>> mp;
        vector<char> first;
        first.push_back(dict[0][0]);
        mp[dict[0][0]].push_back(dict[0]);
        int maxi = 1;
        for(int i=0; i<n; i++){
            maxi = max(maxi, (int)dict[i].length());
            if(dict[i][0] != first.back()) first.push_back(dict[i][0]);
            mp[dict[i][0]].push_back(dict[i]);
        }
        if(first.size() == 1) adj[first[0]] = {};
        else{
            for(int i=0; i<first.size()-1; i++) adj[first[i]].push_back(first[i+1]);
        }
        for(auto i : mp){
            vector<string> v = i.second;
            for(int j=1; j<maxi; j++){
                vector<char> store;
                bool check = false;
                for(auto k : v){
                    if(j < k.length()){
                        check = true;
                        if(store.empty() or k[j] != store.back()) store.push_back(k[j]);
                    }
                }
                if(check == false) break;
                if(store.size() == 1){
                    if(adj[store[0]].size() == 0) adj[store[0]] = {};
                }
                else {for(int a=0; a<store.size()-1; a++) adj[store[a]].push_back(store[a+1]);}
            }
        }
        unordered_map<char, int> indegree;
        for(auto i : adj){
            for(auto j : i.second) indegree[j]++;
        }
        queue<char> q;
        string ans = "";
        for(auto i : indegree){
            if(i.second == 0) q.push(i.first);
        }
        while(!q.empty()){
            char front = q.front();
            q.pop();
            ans.push_back(front);
            for(auto i : adj[front]){
                indegree[i]--;
                if(indegree[i] == 0) q.push(i);
            }
        }
        return ans;
    }
}; //written by me but gave wrong answer.

class Solution {
public:
    string findOrder(string dict[], int n, int k) {
        // Adjacency list for characters
        unordered_map<char, vector<char>> adj;
        // Indegree map to track the number of incoming edges for each character
        unordered_map<char, int> indegree;
        // Initialize indegree for all characters to 0
        for (int i = 0; i < k; i++) indegree['a' + i] = 0;
        // Build the adjacency list by comparing adjacent words
        for (int i = 0; i < n - 1; i++) {
            string word1 = dict[i];
            string word2 = dict[i + 1];
            int len = min(word1.length(), word2.length());
            // Find the first differing character
            for (int j = 0; j < len; j++) {
                if (word1[j] != word2[j]) {
                    adj[word1[j]].push_back(word2[j]);
                    indegree[word2[j]]++;
                    break; // Only the first difference is useful for determining the order
                }
            }
        }
        // Perform topological sort using Kahn's algorithm
        queue<char> q;
        string result = "";
        // Push all characters with 0 indegree into the queue
        for (auto& pair : indegree) {
            if (pair.second == 0) q.push(pair.first);
        }
        // Process the characters in the queue
        while (!q.empty()) {
            char ch = q.front();
            q.pop();
            result += ch;
            // Reduce the indegree of all neighbors
            for (char neighbor : adj[ch]) {
                indegree[neighbor]--;
                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        // If the result length is not equal to k, return an empty string (cycle detected)
        if (result.length() != k) return "";
        return result;
    }
}; //code written by chatGPT and accepted.

//solution given by striver: very simple
class Solution {
	// works for multiple components
private:
	vector<int> topoSort(int V, vector<int> adj[])
	{
		int indegree[V] = {0};
		for (int i = 0; i < V; i++) {
			for (auto it : adj[i]) {
				indegree[it]++;
			}
		}

		queue<int> q;
		for (int i = 0; i < V; i++) {
			if (indegree[i] == 0) {
				q.push(i);
			}
		}
		vector<int> topo;
		while (!q.empty()) {
			int node = q.front();
			q.pop();
			topo.push_back(node);
			// node is in your topo sort
			// so please remove it from the indegree

			for (auto it : adj[node]) {
				indegree[it]--;
				if (indegree[it] == 0) q.push(it);
			}
		}

		return topo;
	}
public:
	string findOrder(string dict[], int N, int K) {
		vector<int>adj[K];
		for (int i = 0; i < N - 1; i++) {
			string s1 = dict[i];
			string s2 = dict[i + 1];
			int len = min(s1.size(), s2.size());
			for (int ptr = 0; ptr < len; ptr++) {
				if (s1[ptr] != s2[ptr]) {
					adj[s1[ptr] - 'a'].push_back(s2[ptr] - 'a');
					break;
				}
			}
		}

		vector<int> topo = topoSort(K, adj);
		string ans = "";
		for (auto it : topo) {
			ans = ans + char(it + 'a');
		}
		return ans;
	}
};

int main(){
    return 0;
}