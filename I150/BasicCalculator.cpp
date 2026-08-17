#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/basic-calculator/description/?envType=study-plan-v2&envId=top-interview-150
//Code written by me and accepted on LeetCode:
class Solution {
private:
    pair<int, int> number(string& s, int idx, int n){
        string str = "";
        int i = idx;
        int val = 0;
        while(i < n and val >= 0 and val <= 9){
            str.push_back(s[i]);
            i++;
            if(i < n) val = s[i] - '0';
        }
        return make_pair(stoi(str), i - 1);
    }
    pair<int, int> solve(string& s, int idx, int n){
        int ans = 0, i = idx + 1;
        bool add = true;
        pair<int, int> res, num = make_pair(0, 0);
        while(i < n){
            int val = s[i] - '0';
            if(s[i] == ')') return make_pair(ans, i);
            else if(val >= 0 and val <= 9){
                num = number(s, i, n);
                if(add) ans += num.first;
                else ans -= num.first;
                i = num.second;
            }
            else if(s[i] == '+') add = true;
            else if(s[i] == '-') add = false;
            else if(s[i] == '('){
                res = solve(s, i, n);
                if(add) ans += res.first;
                else ans -= res.first;
                i = res.second;
            }
            i++;
        }
        return make_pair(ans, 0);
    }
public:
    int calculate(string s) {
        pair<int, int> ans = solve(s, -1, s.length());
        return ans.first;
    }
}; //Better than 45%, & without using stack, TC: O(n), SC: O(1).

//Solution using stack:
class Solution {
public:
    int calculate(string s) {
        long long int sum = 0;
        int sign = 1;
        stack<pair<int,int>> st;
        for(int i=0; i<s.size(); i++){
            if(isdigit(s[i])){
                long long int num = 0;
                while(i<s.size() && isdigit(s[i])){
                    num = num * 10 + (s[i] - '0');
                    i++;
                }
                i--;
                sum += num * sign;
                sign = 1;
            }
            else if(s[i] == '('){
                st.push({sum, sign});
                sum = 0;
                sign = 1;
            }
            else if(s[i] == ')'){
                sum = st.top().first + (st.top().second * sum);
                st.pop();

            }
            else if(s[i] == '-') sign = -1 * sign;
        }
        return sum;
    }
};

int main(){
    return 0;
}