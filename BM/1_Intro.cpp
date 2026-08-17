#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://bit.ly/3Eo8JVW
class Solution {
    public:
    void bitManipulation(int num, int i) {
        vector<int> v;
        int ref = num;
        while(num != 1){
            if(num % 2 == 1) v.push_back(1);
            else v.push_back(0);
            num = num / 2;
        }
        v.push_back(1);
        reverse(v.begin(), v.end());
        num = ref;
        cout<<v[v.size() - i]<<" ";
        if(v[v.size() - i] == 1) cout<<num<<" ";
        else cout<<int(num + pow(2, i-1))<<" ";
        if(v[v.size() - i] == 0) cout<<num;
        else cout<<int(num - pow(2, i-1))<<" ";
    }
};

// XOR of same numbers is 0. So, to swap 2 numbers a and b without using a 3rd number:
// a = a ^ b
// b = a ^ b = a ^ b ^ b = a 
// a = a ^ b = a ^ b ^ a = b

//check it Kth bit is set or not.
//https://www.naukri.com/code360/problems/check-whether-k-th-bit-is-set-or-not_5026446?leftPanelTabValue=SUBMISSION
//approach 1: brute force, take our binary and then traverse backward k times.

//approach 2: do left shift of 1 k times, and then do & with n:
bool isKthBitSet(int n, int k){
    return ((n & (1 << (k-1))) != 0); //or return ((n & (int(pow(2, k-1)))) != 0);
}

//approach 3: do right shift of n, k times, and make the kth bit the rightmost bit, and the do & with 1.

//Q) Set the ith bit of number n
//approach 1: Brute-Force, no need to tell.
//approach 2: Do or of that num with (1 << i) or with pow(2, i).

//Q) Clear the ith bit of number n
//approach 1: Brute-Force, no need to tell.
//approach 2: First do (1 << i). Then do ~(1 << i), then (n & ~(1 << i))

//Q) Toggle the ith bit of number n
//approach 1: Brute-Force, no need to tell.
//approach 2: DO (n ^ (1 << i))

//Q) Remove the rightmost set bit
//approach 1: Brute-Force, no need to tell.
//approach 2: DO (n & (n - 1)) //logic explained in video

//Q) Set the rightmost unset bit
//https://www.geeksforgeeks.org/problems/set-the-rightmost-unset-bit4436/1 
class Solution {
    public:
    int setBit(int n) {
        int ref = n, position = 0;
        while(n%2 == 1){
            n /= 2;
            position++;
        }
        return (ref | (1 << position));
    }
}; //my approach
//approach 2: (n | (n+1))

//Q) Check if the no. is a power of 2
//approach 1: Brute-Force
//approach 2: If the no. is a power of 2, it will have only 1 set bit. So we remove the rightmost set bit. If the no. becomes 0, it is a power of 2.

//Q) Check if a no. is odd or even: if(n & 1 == 1), the no. is odd, else even.

//Q) Count the no. of set bits in a no.
//approach 1: it will be solved with brute force only
int countsetbits(int n){
    int cnt = 0;
    while(n > 1){
        if(n%2 == 1) cnt++; //cnt += n & 1;
        n = n/2; //n = n >> 1;
    }
    if(n == 1) cnt++;
    return cnt;
} //TC: O(Log2 n) and O(31) in worst case, when no. os 2^31.
//approach 2 (this is the best approach): remove rightmost set bits 1 by 1, and keep incrementing count++
//approach 3: STL: int n = __builtin_popcount(78); //gives the no. of set bits in a no.

int main(){
    return 0;
}