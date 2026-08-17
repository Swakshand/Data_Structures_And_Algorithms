//https://leetcode.com/problems/isomorphic-strings/?envType=study-plan-v2&envId=top-interview-150
// Code written by me, faster than 12%
#include<bits/stdc++.h>
using namespace std;
class Solution{
public:
    bool isIsomorphic(string s, string t){
        unordered_map<char, char> m1, m2;
        for(int i=0; i<96; i++){
            m1[' ' + i] = ' ';
            m2[' ' + i] = ' ';
        }
        for(int i=0; i<s.length(); i++){
            if(m1[s[i]] == ' ') m1[s[i]] = t[i];
            if(m1[s[i]] != t[i]) return false;
        }
        for(int i=0; i<s.length(); i++){
            if(m2[t[i]] == ' ') m2[t[i]] = s[i];
            if(m2[t[i]] != s[i]) return false;
        }
        return true;
    }
};

//actual best approaches: https://leetcode.com/problems/isomorphic-strings/solutions/6743940/video-keep-pairs-in-hashmap-2-solutions-bonus-idea/?envType=study-plan-v2&envId=top-interview-150
int main(){
    return 0;
}