//very easy Q:
//https://leetcode.com/problems/word-pattern/?envType=study-plan-v2&envId=top-interview-150
//Code written by me, faster than 100% of C++ submissions:
#include<bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        int n = s.length(), start = 0;
        string str = "";
        for(int i=0; i<n; i++){
            if(s[i] == ' '){
                str = s.substr(start, i - start);
                words.push_back(str);
                start = i + 1;
            }
        }
        words.push_back(s.substr(start, n - start));
        if(pattern.length() != words.size()) return false;
        unordered_map<char, string> m1;
        unordered_map<string, char> m2;
        for(int i=0; i<pattern.length(); i++){
            char ch = pattern[i];
            string st = words[i];
            if(m1.find(ch) == m1.end()) m1[ch] = st;
            else if(m1[ch] != st) return false;
            if(m2.find(st) == m2.end()) m2[st] = ch;
            else if(m2[st] != ch) return false;
        }
        return true;
    }
};