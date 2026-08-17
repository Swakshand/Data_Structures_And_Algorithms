#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/minimum-window-substring/description/?envType=study-plan-v2&envId=top-interview-150
//approach 1: Brute force: Generate all possible substrings of s and check if they contain all characters of t.
// Time Complexity: O(n^3) where n is the length of string s.

//approach 2: Sliding window with two pointers, using unordered_map to count characters in t and s.:
class Solution {
    private:
    bool check(unordered_map<char, int>& ms, unordered_map<char, int>& mt){
        for(auto i : mt){
            char ch = i.first;
            if(ms.find(ch) == ms.end() or ms[ch] < mt[ch]) return false;
        }
        return true;
    }
    public:
    string minWindow(string s, string t) {
        int m = s.length(), n = t.length();
        if(n > m) return "";
        string ans = "";
        unordered_map<char, int> ms, mt;
        for(int i=0; i<n; i++) mt[t[i]]++;
        int l = 0, r = 0;
        while(r < m){
            char ch = s[r];
            ms[ch]++;
            if(check(ms, mt)){
                while(ms[s[l]] > mt[s[l]]){
                    ms[s[l]]--;
                    l++;
                }
                string str = s.substr(l, r - l + 1);
                if(ans.length() == 0) ans = str;
                else if(ans.length() > str.length()) ans = str;
            }
            r++;
        }
        return ans;
    }
};
//Code written by me, faster than 5% of C++ submissions.
//Considering all smallcase characters, TC: (2m + n)*26, and SC: O(26) = O(1) for the unordered_map.

//approach 3: explore more optimized solutions by your own: https://leetcode.com/problems/minimum-window-substring/solutions/6808125/simple-solution-with-explaination/?envType=study-plan-v2&envId=top-interview-150
int main(){
    return 0;
}