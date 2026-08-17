#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/word-ladder/1
class Solution{
    public:
    int wordLadderLength(string startWord, string targetWord, vector<string>& wordList){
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
}; //written by me and accepted. TC: O(N^2 * M) + O(N + M) in worst case.

//solution given by striver, almost same:
class Solution {
    public:
    int wordLadderLength(string startWord, string targetWord, vector<string>& wordList) {
        queue<pair<string, int>> q;
        q.push({startWord, 1});
        unordered_set<string> st(wordList.begin(), wordList.end());
        st.erase(startWord);
        while(!q.empty()) {
            string word = q. front().first;
            int steps = q. front().second;
            q.pop();
            if(word == targetWord) return steps;
            // TC: N * word. lenght * 26
            for(int i=0;i<word.size();i++) {
                char original = word[i];
                for(char ch = 'a'; ch <= 'z'; ch++) {
                    word[i] = ch;
                    if(st.find(word) != st.end()) {
                        st.erase(word);
                        q.push({word, steps + 1});
                    }
                }
                word[i] = original;
            }
        }
        return 0;
    }
};

int main(){
    return 0;
}