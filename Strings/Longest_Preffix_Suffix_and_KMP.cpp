#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/longest-prefix-suffix2527/1
//approach 1: Brute-Force

//approach 2: Gaand faar approach
class Solution {
    public:
    int lps(string str) {
        int n = str.length();
        vector<int> lps(n, 0);
        int i = 1, prevlps = 0;
        while(i < n){
            if(str[i] == str[prevlps]){
                lps[i] = prevlps + 1;
                prevlps++;
                i++;
            }
            else if(prevlps == 0){
                lps[i] = 0;
                i++;
            }
            else prevlps = lps[prevlps - 1];
        }
        return prevlps;
    }
}; //TC; O(2*N). Dry run on string: "AAACAAAA".

//KMP code:
//https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/description/
class Solution{
public:
    int strStr(string haystack, string needle){
        int n = haystack.length(), m = needle.length();
        vector<int> lps(m, 0);
        int i = 1, prevlps = 0;
        while(i < m){
            if(needle[i] == needle[prevlps]){
                lps[i] = prevlps + 1;
                i++; prevlps++;
            }
            else if(prevlps == 0){
                lps[i] = 0; i++;
            }
            else prevlps = lps[prevlps - 1];
        }
        i = 0;
        int j = 0;
        while(i < n){
            if(haystack[i] == needle[j]){
                i++; j++;
            }
            else{
                if(j == 0) i++;
                else j = lps[j - 1];
            }
            if(j == m) return (i - m);
        }
        return -1;
    }
}; //TC: O(N + M). Dry Run on: "AAAXAAAX" and "AAAA", and "AAAXAAAA" and "AAAA".

int main(){
    return 0;
}