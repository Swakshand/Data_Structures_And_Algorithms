#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/factorials-of-large-numbers2508/1?page=1&category=Strings&difficulty=Medium&sortBy=submissions
class Solution{
    private:
    string add(string s, int n){
        string ans = "";
        int i = s.length() - 1, carry = 0;
        while(i >= 0){
            int num = ((s[i] - '0') * n) + carry;
            if(num < 10){
                ans.push_back('0' + num);
                carry = 0;
            }
            else{
                ans.push_back('0' + (num % 10));
                carry = num / 10;
            }
            i--;
        }
        if(carry != 0){
            while(carry > 0){
                ans.push_back('0' + (carry % 10));
                carry /= 10;
            }
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
    public:
    vector<int> factorial(int N){
        vector<int> ans;
        string s = "1";
        for(int i=1; i<=N; i++) s = add(s, i);
        for(int i=0; i<s.length(); i++) ans.push_back(s[i] - '0');
        return ans;
    }
};

//No need of string, we can directly do it using array.

int main(){
    return 0;
}