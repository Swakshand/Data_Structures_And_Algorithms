#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/sum-of-beauty-of-all-substrings/description/
//approach 1: Brute force.

//approach 2: Using a vector of size 26:
class Solution {
public:
    int beautySum(string s) {
        int n = s.length(), ans = 0;
        for(int i=0; i<n; i++){
            vector<int> v(26, 0);
            for(int j=i; j<n; j++){
                v[s[j] - 'a']++;
                int maxi = 0, mini = 1000;
                for(int k=0; k<26; k++){
                    if(v[k] != 0){
                        maxi = max(maxi, v[k]);
                        mini = min(mini, v[k]);
                    }
                }
                ans += (maxi - mini);
            }
        }
        return ans;
    }
};

//approach 3: Same code can be written using an unordered_map<char, int> in less time.

int main(){
    return 0;
}