#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/minimum-characters-to-be-added-at-front-to-make-string-palindrome/1?page=1&difficulty
//approach 1: Absolute brute-force: insert every character from the last in the first place, and check if it is a palindrome. As soon as it is a palindrome, return the count.
//TC: O(N^2) and SC: O(N)

//approach 2: Brute-Force: Check for every possible substring starting from index 0:
class Solution {
public:
    bool check_pal(string str){
        int n = str.length();
        int i=0,j=n-1;
        while(i<=j){
            if(str[i]!=str[j]) return false;
            i++; j--;
        }
        return true;
    }
    int minChar(string str){
        int added = 0, n = str.length();
        while(n>0){
            if(check_pal(str.substr(0,n-added))) break;
            else added++;
        }
        return added;
    }
}; //TC: O(N^2)

//approach 3:
class Solution{
    public:
    int minChar(string& s){
        int n = s.length();
        int i = 0, j = n - 1, last_idx = n - 1;
        while(i < j){
            if(s[i] == s[j]){
                i++; j--;
            }
            else{
                i = 0;
                j = last_idx - 1;
                last_idx--;
            }
        }
        return (n - last_idx - 1);
    }
}; //modification of above approach.

//approach 4: Using KMP algo
class Solution{
    public:
    int minChar(string& s){
        int n = s.length();
        string temp = "";
        temp += s;
        temp.push_back('*');
        reverse(s.begin(), s.end());
        temp += s;
        vector<int> lps((2*n + 1), 0);
        int i = 1, prevlps = 0;
        while(i < (2*n + 1)){
            if(temp[i] == temp[prevlps]){
                lps[i] = prevlps + 1;
                i++; prevlps++;
            }
            else if(prevlps == 0){
                lps[i] = 0; i++;
            }
            else prevlps = lps[prevlps - 1];
        }
        return (n - lps[2*n]);
    }
};

int main(){
    return 0;
}