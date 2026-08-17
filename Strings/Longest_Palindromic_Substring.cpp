#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/longest-palindromic-substring/
//approach 1: brute force: generate all substrings, then check each one individually. TC: O(N^3)

//approach 2: store all substrings in a 2D vector<vector<string>>
class Solution {
public:
    string longestPalindrome(string s) {
        string ans = "";
        int maxlen = 0, n = s.length();
        vector<vector<string>> v(n, vector<string>(n, ""));
        for(int i=0; i<n; i++){
            string str = "";
            for(int j=i; j<n; j++){
                str.push_back(s[j]);
                v[i][j] = str;
            }
        }
        for(int i=0; i<n; i++){
            string str = "";
            for(int j=i; j>=0; j--){
                str.push_back(s[j]);
                if(str == v[j][i]){
                    if(str.length() > maxlen){
                        maxlen = str.length();
                        ans = str;
                    }
                }
            }
        }
        return ans;
    }
}; //Gave TLE on large TCs.

//approach 3: Expanding around centre:
class Solution {
public:
    string longestPalindrome(string s) {
        string ans = "";
        int maxlen = 0, n = s.length();
        for(int i=0; i<n; i++){
            int l = i, r = i;
            while((l >= 0 and r < n) and (s[l] == s[r])){
                int len = r - l + 1;
                if(len >= maxlen){
                    maxlen = len;
                    ans = s.substr(l, len);
                }
                l--; r++;
            }
        }
        for(int i=0; i<n-1; i++){
            int l = i, r = i + 1;
            while((l >= 0 and r < n) and (s[l] == s[r])){
                int len = r - l + 1;
                if(len >= maxlen){
                    maxlen = len;
                    ans = s.substr(l, len);
                }
                l--; r++;
            }
        }
        return ans;
    }
}; //Accepted!

//approach 4: Given by ChatGPT:
class Solution {
public:
    string longestPalindrome(string s) {
        string ans = "";
        int maxlen = 0, n = s.length(); // Initialize maxlen to 0
        vector<vector<bool>> v(n, vector<bool>(n, false)); // Use a 2D vector of booleans for palindrome checks
        // Single character substrings are palindromes
        for (int i = 0; i < n; i++) {
            v[i][i] = true;
            ans = s[i]; // Update ans with any single character palindrome
            maxlen = 1;
        }
        // Check for two-character palindromes
        for (int i = 0; i < n - 1; i++) {
            if (s[i] == s[i + 1]) {
                v[i][i + 1] = true;
                ans = s.substr(i, 2); // Update with this two-character palindrome
                maxlen = 2;
            }
        }
        // Check for palindromes of length 3 or more
        for (int length = 3; length <= n; length++) {
            for (int i = 0; i <= n - length; i++) {
                int j = i + length - 1;
                if (s[i] == s[j] && v[i + 1][j - 1]) {
                    v[i][j] = true;
                    if (length > maxlen) {
                        maxlen = length;
                        ans = s.substr(i, length);
                    }
                }
            }
        }
        return ans;
    }
}; //accepted!

int main(){
    return 0;
}