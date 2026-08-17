#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/search-pattern0205/1
//approach 1: Brute-Force

//approach 2: modified KMP:
class Solution{
    public:
    vector<int> search(string& pat, string& txt){
        vector<int> ans;
        string haystack = txt, needle = pat;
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
            if(j == m){
                ans.push_back(i - m + 1);
                j = lps[j - 1];
            }
        }
        return ans;
    }
};

int main(){
    return 0;
}