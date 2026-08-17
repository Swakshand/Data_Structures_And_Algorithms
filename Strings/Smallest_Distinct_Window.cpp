#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/smallest-distant-window3132/1?page=1&difficulty
//approach 1: Brute-Force: Find and traverse all substrings.

//approach 2: Using a vector and 2-ptr approach: TC: O(128*N) and SC: O(128)
class Solution{
    public:
    int findSubString(string str){
        int n = str.length(), ans = INT_MAX;
        vector<int> v1(64, 0);
        vector<int> v2(64, 0);
        for(int i=0; i<n; i++) v1[str[i] - 'A']++;
        int l = 0, r = 0;
        v2[str[0] - 'A']++;
        while(r < n){
            bool present = true;
            for(int i=0; i<64; i++){
                if(v1[i] != 0 and v2[i] == 0){present = false; break;}
            }
            if(present){
                ans = min(ans, r - l + 1);
                v2[str[l] - 'A']--;
                l++;
            }
            else{
                r++;
                if(r < n) v2[str[r] - 'A']++;
            }
        }
        return ans;
    }
};

//approach 3: Using an unordered_map<char, int>
class Solution{
    public:
    int findSubString(string str){
        int n = str.length(), ans = INT_MAX;
        unordered_map<char, int> m1, m2;
        for(int i=0; i<n; i++) m1[str[i]]++;
        int l = 0, r = 0;
        m2[str[0]]++;
        while(r < n){
            bool present = true;
            for(auto i : m1){
                if(m1[i.first] != 0 and m2[i.first] == 0){present = false; break;}
            }
            if(present){
                ans = min(ans, r - l + 1);
                m2[str[l]]--;
                l++;
            }
            else{
                r++;
                if(r < n) m2[str[r]]++;
            }
        }
        return ans;
    }
}; //But this gave TLE

int main(){
    return 0;
}