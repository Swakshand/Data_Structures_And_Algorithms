#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/substring-with-concatenation-of-all-words/description/?envType=study-plan-v2&envId=top-interview-150
//approach 1: Extreme brute force: try to generate all possible permutations of words vector, ans then compare with string s.
// Time Complexity: O(n! * n * m) where n is the number of words and m is the average length of the words.

//approach 2: Sliding window:
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;
        int slen = s.length(), vlen = words.size(), wordlen = words[0].length();
        int windowlen = vlen * wordlen;
        if(slen < windowlen) return {};
        multiset<string> s1;
        for(auto i : words) s1.insert(i);
        for(int i=0; i<=(slen - windowlen); i++){
            multiset<string> s2;
            for(int j=i; j<(windowlen + i); j+=wordlen){
                string str = s.substr(j, wordlen);
                s2.insert(str);
            }
            if(s1 == s2) ans.push_back(i);
        }
        return ans;
    }
}; //have TLE
//Time Complexity: O(n * m * vlen) where n is the length of string s, m is the length of each word, and vlen is the number of words.

//approach 3:
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;
        int slen = s.length(), vlen = words.size(), wordlen = words[0].length();
        int windowlen = vlen * wordlen;
        if(slen < windowlen) return {};
        multiset<string> s1;
        for(auto i : words) s1.insert(i);
        for(int i=0; i<wordlen; i++){ //this is where I was making a mistake in the previous approach. We dont need to check every window, ie(for(int i=0; i<slen; i++)), we only need to check the first wordlen characters. It would automatically cover all the windows.
            multiset<string> s2;
            for(int j=i; j<(windowlen + i); j+=wordlen){
                string str = s.substr(j, wordlen);
                s2.insert(str);
            }
            if(s1 == s2) ans.push_back(i);
            for(int j=(windowlen + i); j<=(slen - wordlen); j+=wordlen){
                string toremove = s.substr(j - windowlen, wordlen);
                multiset<string> :: iterator it = s2.find(toremove);
                s2.erase(it);
                string str2 = s.substr(j, wordlen);
                s2.insert(str2);
                if(s1 == s2) ans.push_back(j - windowlen + wordlen);
            }
        }
        return ans;
    }
}; //TC: O(T*W*L) where T is the number of test cases, W is the number of words, and L is the length of each word. SC: O(W) for the multiset.

//approach 4: Using unordered_map: We can use an unordered_map to store the frequency of each word in the words vector and then use a sliding window approach to check if the substring matches the frequency of the words.
int main(){
    return 0;
}