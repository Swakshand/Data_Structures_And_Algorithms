#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/longest-substring-without-repeating-characters/description/
//approach 1: Brute-Force

//approach 2: 2-pointer:
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.length(), ans = 0;
        if(n == 0 or n == 1) return n;
        vector<int> v(100, 0);
        int l = 0, r = 0;
        v[s[0] - ' '] = 1;
        while(r < n){
            int count = 0;
            bool unique = true;
            for(int i=0; i<100; i++){
                if(v[i] == 1) count++;
                else if(v[i] > 1){
                    unique = false;
                    break;
                }
            }
            if(unique){
                ans = max(ans, r - l + 1);
                r++;
                if(r < n) v[s[r] - ' ']++;
            }
            else{
                v[s[l] - ' ']--; l++;
            }
        }
        return ans;
    }
};

//approach 3: Almost same approach:
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.length(), ans=1, count=1;
        if(n==0 or n==1) return n;
        vector<int> v(128, 0);
        int l=0, r=1;
        v[s[l]-' ']++;
        while(r<n and l<n){
            int index = s[r]-' ';
            v[index]++;
            count++;
            if(v[index] == 1) ans = max(ans, count);
            else{
                while(v[index] > 1){
                    v[s[l] - ' ']--;
                    count--;
                    l++;
                }
            }
            r++;
        }
        return ans;
    }
};

//approach 4: Just use unordered_set<char> in place of vector
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.length();
        int maxLength = 0;
        unordered_set<char> charSet;
        int left = 0;
        
        for (int right = 0; right < n; right++) {
            if (charSet.count(s[right]) == 0) {
                charSet.insert(s[right]);
                maxLength = max(maxLength, right - left + 1);
            } else {
                while (charSet.count(s[right])) {
                    charSet.erase(s[left]);
                    left++;
                }
                charSet.insert(s[right]);
            }
        }
        
        return maxLength;
    }
};

//approach 5: Just use unordered_map<char, int> in place of vector:
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.length();
        int maxLength = 0;
        unordered_map<char, int> charMap;
        int left = 0;
        
        for (int right = 0; right < n; right++) {
            if (charMap.count(s[right]) == 0 || charMap[s[right]] < left) {
                charMap[s[right]] = right;
                maxLength = max(maxLength, right - left + 1);
            } else {
                left = charMap[s[right]] + 1;
                charMap[s[right]] = right;
            }
        }
        
        return maxLength;
    }
};

int main(){
    return 0;
}