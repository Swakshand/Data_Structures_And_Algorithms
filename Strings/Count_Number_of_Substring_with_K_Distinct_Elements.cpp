#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/count-number-of-substrings4528/1
//approach 1: Brute-Force: Generate all possible substring, store them, and then again traverse through them and count no. of distinct elements. TC: O(N^3)

//approach 2: Make a vector of size 26, and then find no. of distinct elements then and there. TC: O(N^2 * 26).

//approach 3: written by me as explained in GFG video, but gave TLE after 10 TCs:
class Solution{
    private:
    long long int AtLeastKDistinctAlphabets(string& s, int n, int k){
        long long int ans = 0;
        vector<int> v(26, 0);
        int l = 0, r = 0;
        v[s[0] - 'a']++;
        while(r < n){
            int count = 0;
            for(int i=0; i<26; i++){
                if(v[i] != 0) count++;
            }
            if(count == k){
                ans += (n - r);
                v[s[l] - 'a']--;
                l++;
            }
            else{
                r++;
                if(r < n) v[s[r] - 'a']++;
            }
        }
        return ans;
    }
    public:
    long long int substrCount(string s, int k){
        int n = s.length();
        long long int ans = AtLeastKDistinctAlphabets(s, n, k) - AtLeastKDistinctAlphabets(s, n, k+1);
        return ans;
    }
};

//approach 4: Same approach, but without using 26 size array:
class Solution{
    private:
    long long int AtLeastKDistinctAlphabets(string& s, int n, int k){
        long long int ans = 0;
        vector<int> v(26, 0);
        int l = 0, r = 0;
        v[s[0] - 'a']++;
        int count = 1;
        while(r < n){
            if(count >= k){
                ans += (n - r);
                v[s[l] - 'a']--;
                if(v[s[l] - 'a'] == 0) count--;
                l++;
            }
            else{
                r++;
                if(r < n){
                    v[s[r] - 'a']++;
                    if(v[s[r] - 'a'] == 1) count++;
                }
            }
        }
        return ans;
    }
    public:
    long long int substrCount(string s, int k){
        int n = s.length();
        long long int ans = AtLeastKDistinctAlphabets(s, n, k) - AtLeastKDistinctAlphabets(s, n, k+1);
        return ans;
    }
};

int main(){
    return 0;
}