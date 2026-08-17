#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/repeated-string-match/description/
class Solution {
    public:
    int strmatch(string haystack, string needle){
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
    public:
    int repeatedStringMatch(string a, string b) {
        int n1 = a.length(), n2 = b.length(), r, rem;
        string s;
        if(n2 <= n1){
            if(strmatch(a, b) != -1) return 1;
            else{
                s = a + a;
                if(strmatch(s, b) != -1) return 2;
            }
        }
        else{
            r = n2 / n1;
            rem = n2 % n1;
            s = a;
            if(rem == 0){
                for(int i=0; i<r-1; i++) s += a;
                if(strmatch(s, b) != -1) return r;
                s += a;
                if(strmatch(s, b) != -1) return (r + 1);
            }
            else{
                for(int i=0; i<r; i++) s += a;
                if(strmatch(s, b) != -1) return (r + 1);
                s += a;
                if(strmatch(s, b) != -1) return (r + 2);
            }
        }
        return -1;
    }
};

int main(){
    return 0;
}