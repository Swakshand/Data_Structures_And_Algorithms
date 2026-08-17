#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/happy-number/description/?envType=study-plan-v2&envId=top-interview-150
//My Solution (Absolute Brute Force, should not even be told in an interview):
class Solution {
    private:
    int solve(int n){
        int ans = 0;
        while(n > 9){
            int digit = n % 10;
            n /= 10;
            ans += (digit * digit);
        }
        ans += (n * n);
        return ans;
    }
    public:
    bool isHappy(int n) {
        unordered_set<int> s;
        s.insert(1);
        s.insert(10);
        s.insert(100);
        s.insert(13);
        s.insert(31);
        s.insert(68);
        s.insert(86);
        s.insert(23);
        s.insert(32);
        s.insert(28);
        s.insert(82);
        s.insert(19);
        s.insert(91);
        int i = 100;
        while(i >= 0){
            int sq = solve(n);
            if(s.find(sq) != s.end()) return true;
            n = sq;
            i--;
        }
        return false;
    }
}; //Faster than 100%. TC: O(1) and SC: O(1) as we are using a set of constant size. 

//approach 2: Using a set to store the numbers we have seen so far. If we see a number that we have already seen, then we can conclude that we are in a cycle and hence the number is not happy.
//TC: O(log n) where n is the input number.
class Solution {
    private:
    int solve(int n){
        int ans = 0;
        while(n > 0){
            int digit = n % 10;
            n /= 10;
            ans += (digit * digit);
        }
        return ans;
    }
    public:
    bool isHappy(int n) {
        unordered_set<int> s;
        s.insert(n);
        while(true){
            int sq = solve(n);
            if(sq == 1) return true;
            if(s.find(sq) != s.end()) return false;
            s.insert(sq);
            n = sq;
        }
        return false;
    }
};

//approach 3:
class Solution {
public:
    bool isHappy(int n) {
        if(n==1 || n==7) return true;
        else if(n < 10) return false;
        else{
            int sum = 0;
            while(n > 0){
                int temp = n % 10;
                sum += temp * temp;
                n = n / 10;
            }
            return isHappy(sum);
        }
    }
}; //Time complexity: O(logN), Space complexity: O(logN) due to the recursion stack.

// Best solution is by using Floyd's Cycle Detection Algorithm.
int main(){
    return 0;
}