#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/word-ladder-ii/1
class Solution{
    private:
    int wordLadderLength(unordered_map<string, vector<string>>& adj, string startWord, string targetWord, vector<string>& wordList){
        unordered_map<string, bool> visited;
        queue<pair<string, int>> q;
        q.push({startWord, 1});
        visited[startWord] = true;
        while(!q.empty()){
            pair<string, int> p = q.front();
            q.pop();
            string word = p.first;
            int dist = p.second;
            if(word == targetWord){
                return dist;
            }
            for(auto i : adj[word]){
                if(!visited[i]){
                    visited[i] = true;
                    q.push({i, dist + 1});
                }
            }
        }
        return 0;
    }
    void dfs(unordered_map<string, vector<string>>& adj, string word, string targetWord, 
    int dist, set<vector<string>>& s, vector<string> v, int curr, unordered_map<string, bool>& visited){
        v.push_back(word);
        if(curr == dist){
            if(word == targetWord) s.insert(v);
            v.pop_back();
        }
        else{
            visited[word] = true;
            for(auto i : adj[word]){
                if(!visited[i]) dfs(adj, i, targetWord, dist, s, v, curr+1, visited);
            }
            visited[word] = false;
            v.pop_back();
        }
    }
    public:
    vector<vector<string>> findSequences(string startWord, string targetWord, vector<string>& wordList){
        int n = wordList.size(), m = startWord.length();
        bool check = false;
        for(int i=0; i<n; i++){
            if(wordList[i] == startWord){
                check = true;
                break;
            }
        }
        if(!check) wordList.push_back(startWord);
        unordered_map<string, vector<string>> adj;
        for(int i=0; i<wordList.size(); i++){
            string word = wordList[i];
            for(int j=0; j<m; j++){
                char ch = word[j];
                for(int k=0; k<n; k++){
                    if(wordList[k] != word){
                        string str = wordList[k];
                        str[j] = ch;
                        if(str == word){
                            adj[word].push_back(wordList[k]);
                            adj[wordList[k]].push_back(word);
                        }
                    }
                }
            }
        }
        int dist = wordLadderLength(adj, startWord, targetWord, wordList);
        vector<vector<string>> ans;
        vector<string> v;
        unordered_map<string, bool> visited;
        set<vector<string>> s;
        dfs(adj, startWord, targetWord, dist, s, v, 1, visited);
        for(auto i : s) ans.push_back(i);
        return ans;
    }
}; //written by me using prev. Q Code, but gave TLE after 154/202 TCs.

//code explained by striver:
class Solution{
    public:
    vector<vector<string>> findSequences(string beginWord, string endWord, vector<string>& wordList){
        vector<vector<string>> ans;
        unordered_set<string> s;
        for(int i=0; i<wordList.size(); i++) s.insert(wordList[i]);
        queue<pair<vector<string>, int>> q;
        vector<string> vec = {beginWord};
        q.push(make_pair(vec, 1));
        if(s.find(beginWord) != s.end()) s.erase(beginWord);
        int find_level = INT_MAX, prev_seq_length = 1;
        vector<string> v;
        while(!q.empty()){
            pair<vector<string>, int> p = q.front();
            q.pop();
            vector<string> seq = p.first;
            int length = p.second;
            if(seq[length - 1] == endWord){
                ans.push_back(seq);
                find_level = length;
            }
            if(length > find_level) break;
            if(length > prev_seq_length){
                prev_seq_length = length;
                for(int i=0; i<v.size(); i++){
                    if(s.find(v[i]) != s.end()) s.erase(v[i]);
                }
                v.clear();
            }
            string word = seq[length - 1];
            for(int i=0; i<word.length(); i++){
                char original = word[i];
                for(int j=0; j<26; j++){
                    if('a' + j != original){
                        word[i] = 'a' + j;
                        if(s.find(word) != s.end()){
                            v.push_back(word);
                            seq.push_back(word);
                            q.push(make_pair(seq, length + 1));
                            seq.pop_back();
                        }
                    }
                }
                word[i] = original;
            }
        }
        return ans;
    }
}; //Very difficult to predict TC for this problem. It varies from example to example.

//Try to see the next solution of this question in vid 31, but that is only for CP and not for interviews. That is most optimal approach.

int main(){
    return 0;
}