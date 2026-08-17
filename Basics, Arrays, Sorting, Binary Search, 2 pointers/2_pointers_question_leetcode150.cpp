#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/submissions/1122030013/?envType=study-plan-v2&envId=top-interview-150
class Solution {
public:
    int strStr(string haystack, string needle) {
        int ans=-1, small=needle.length(), big=haystack.length();
        int p1=-1, p2=-1;
        bool equal;
        if(small <= big){
            for(int i=0; i<big; i++){
                if(haystack[i]==needle[0]){
                    p1=i;
                    p2=i;
                    equal=true;
                    for(int j=0; j<small; j++){
                        if(needle[j]==haystack[p2]){
                            p2++;
                        }
                        else{
                            equal=false;
                            break;
                        }
                    }
                    if(equal==true){
                        return p1;
                    }
                    if(equal==false){
                        p1=-1;
                        p2=-1;
                    }
                }
            }
        }
        return ans;
    }
}; //fairly easy
int main(){
    return 0;
}