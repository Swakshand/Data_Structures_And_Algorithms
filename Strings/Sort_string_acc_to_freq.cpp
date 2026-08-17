#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/sort-characters-by-frequency/
//approach 1:
class Solution {
public:
    string frequencySort(string s) {
        int n = s.length();
        unordered_map<char, int> m;
        for(int i=0; i<n; i++) m[s[i]]++;
        set<pair<int, char>> st;
        for(auto i : m) st.insert(make_pair(i.second, i.first));
        string ans = "";
        for(auto i : st){
            ans += string(i.first, i.second);
            // ans.append(i.second, i.first);
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
}; //my approach: better than 35% TC.

//approach 2: same approach, just we used a PQ instead of a set:
class Solution {
public:
    string frequencySort(string s) {
        auto cmp = [](const pair<char, int>& a, const pair<char, int>& b) {
            return a.second < b.second;
        };
        priority_queue<pair<char, int>, vector<pair<char, int>>, decltype(cmp)> pq(cmp);
        unordered_map<char, int> hm;
        for (char c : s) hm[c]++;
        for (const auto& entry : hm) pq.push(make_pair(entry.first, entry.second));
        string result = "";
        while (!pq.empty()) {
            pair<char, int> p = pq.top();
            pq.pop();
            result.append(p.second, p.first);
        }
        return result;
    }
};

//approach 3: using MultiMap:
class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char,int> mp;
        multimap<int,char> r;
        for(auto a : s) mp[a]++;
        for(auto a : mp) r.insert({a.second, a.first});
        string ss="";
        for(auto it = r.rbegin(); it != r.rend(); ++it) ss += string(it->first, it->second);
        return ss;
    }
};

//approach 4: using a 2D array:
class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char, int> freqMap;
        for (char c : s) freqMap[c]++;
        vector<vector<char>> buckets(s.size() + 1);
        for (const auto& entry : freqMap) {
            char c = entry.first;
            int freq = entry.second;
            buckets[freq].push_back(c);
        }
        string res;
        for (int i = buckets.size() - 1; i > 0; i--) {
            for (char c : buckets[i]) res.append(i, c);
        }
        return res;
    }
};

int main(){
    return 0;
}