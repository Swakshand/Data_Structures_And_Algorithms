#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//naive algorithm gives the answer in O(mn) TC, but the KMP algo gives the answer ini O(n+m) TC

//https://practice.geeksforgeeks.org/problems/search-pattern0205/1
class Solution{
    private:
    vector<int> preffix_array(string s){
        vector<int> ans;
        int n=s.length();
        for(int i=0; i<n; i++){
            int count=0;
            for(int j=1; j<=((i+1)/2); j++){
                if(s.substr(0, j)==s.substr(i+1-j, j)) count=j;
            }
            ans.push_back(count);
        }
        return ans;
    }
    public:
    vector<int> search(string pat, string txt){
        vector<int> ans;
        int n=txt.length(), m=pat.length();
        vector<int> pi_table=preffix_array(pat);
        int i=0, j=-1;
        while(i<=n){
            if(j==m-1){
                ans.push_back(i-m+1);
                j=pi_table[j]-1;
            }
            if(i<n){
                if(j==-1 && txt[i]!=pat[j+1]) i++;
                if(txt[i]==pat[j+1]){
                    i++;
                    j++;
                }
                else{
                    j=pi_table[j]-1;
                }
            }
            else i++;
        }
        return ans;
    }
}; //correct logic, but gave TLE.

//ans is discussed in this video: https://www.youtube.com/watch?v=lhhqbGH7Pao
vector<int> preffix_function(string s){
    int n=s.length();
    vector<int> pi(n, 0);
    for(int i=0; i<n; i++){
        for(int k=0; k<=i; k++){
            if(s.substr(0, k)==s.substr(i-k+1, k)) pi[i]=k;
        }
    }
    return pi;
} //but this func itself has O(n^3) TC, so we need to optimize this function
vector<int> preffix_function(string s){
    int n=s.length();
    vector<int> pi(n, 0);
    for(int i=1; i<n; i++){
        int j=pi[i-1];
        while(j>0 and s[i]!=s[j]){
            j=pi[j-1];
        }
        if(s[i]==s[j]) j++;
        pi[i]=j;
    }
    return pi;
} //Now, the TC of this function is O(N)

//so, my code that finally got accepted
class Solution{
    private:
        vector<int> preffix_array(string s){
            int n=s.length();
            vector<int> pi(n, 0);
            for(int i=1; i<n; i++){
                int j=pi[i-1];
                while(j>0 and s[i]!=s[j]){
                    j=pi[j-1];
                }
                if(s[i]==s[j]) j++;
                pi[i]=j;
            }
            return pi;
        }
    public:
        vector<int> search(string pat, string txt){
            vector<int> ans;
            int n=txt.length(), m=pat.length();
            vector<int> pi_table=preffix_array(pat);
            int i=0, j=-1;
            while(i<=n){
                if(j==m-1){
                    ans.push_back(i-m+1);
                    j=pi_table[j]-1;
                }
                if(i<n){
                    if(j==-1 && txt[i]!=pat[j+1]) i++;
                    if(txt[i]==pat[j+1]){
                        i++;
                        j++;
                    }
                    else{
                        j=pi_table[j]-1;
                    }
                }
                else i++;
            }
            return ans;
        }
};
int main(){
    return 0;
}