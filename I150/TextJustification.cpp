//https://leetcode.com/problems/text-justification/description/?envType=study-plan-v2&envId=top-interview-150
//Code written by me, faster than 100%
#include<bits/stdc++.h>
using namespace std;
class Solution{
    private:
    string nspaces(int n){
        string s = "";
        for(int i=0; i<n; i++) s.push_back(' ');
        return s;
    }
    public:
    vector<string> fullJustify(vector<string>& words, int maxWidth){
        vector<string> ans;
        int n = words.size(), linelength = 0, i = 0, acl = 0, wordsinlastsentence = 0;
        while(i < n){
            vector<string> v;
            while((i < n) and (linelength + words[i].length() <= maxWidth)){
                v.push_back(words[i]);
                linelength += (words[i].length() + 1);
                acl += words[i].length();
                if(linelength > maxWidth) linelength--;
                i++;
            }
            int diff = maxWidth - acl, q = 0, r = 0;
            if(v.size() > 1) q = diff / (v.size() - 1), r = diff % (v.size() - 1);
            string s = "", last = v.back();
            v.pop_back();
            for(string i : v){
                if(r == 0) s += (i + nspaces(q));
                else{
                    s += (i + nspaces(q + 1));
                    r--;
                }
            }
            s += last;
            if(v.empty()) s += nspaces(maxWidth - s.length());
            ans.push_back(s);
            linelength = 0;
            acl = 0;
            wordsinlastsentence = v.size() + 1;
        }
        ans.pop_back();
        i = n - wordsinlastsentence;
        string str = "";
        while(i < n){
            str += words[i];
            str.push_back(' ');
            i++;
        }
        str.pop_back();
        str += nspaces(maxWidth - str.length());
        ans.push_back(str);
        return ans;
    }
};

int main(){
    return 0;
}
//Best logical solution: https://leetcode.com/problems/text-justification/solutions/3952119/94-14-2-approaches-greedy/?envType=study-plan-v2&envId=top-interview-150
//Best logical solution: https://leetcode.com/problems/text-justification/solutions/6737200/text-justification-code-explanation-beats-100-00-c-o-n-maxwidth/?envType=study-plan-v2&envId=top-interview-150 