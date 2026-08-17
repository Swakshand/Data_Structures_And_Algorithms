#include<bits/stdc++.h>
using namespace std;

//https://leetcode.com/problems/insert-delete-getrandom-o1/submissions/1652441895/?envType=study-plan-v2&envId=top-interview-150
class RandomizedSet {
public:
    vector<int> v;

    RandomizedSet() {
    }
    
    bool insert(int val) {
        auto it = lower_bound(v.begin(), v.end(), val);
        if (it != v.end() && *it == val) return false;
        v.insert(it, val);  // insert in sorted order
        return true;
    }
    
    bool remove(int val) {
        auto it = lower_bound(v.begin(), v.end(), val);
        if (it != v.end() && *it == val) {
            v.erase(it);
            return true;
        }
        return false;
    }
    
    int getRandom() {
        int randNum = rand() % v.size();
        return v[randNum];
    }
};

//More optimized O(1) solution using map:
class RandomizedSet {
public:
    vector<int> v;
    unordered_map<int, int> mp;

    RandomizedSet() {}
    
    bool insert(int val) {
        if (mp.count(val)) return false;
        v.push_back(val);
        mp[val] = v.size() - 1;
        return true;
    }
    
    bool remove(int val) {
        if (!mp.count(val)) return false;
        int last = v.back();
        int idx = mp[val];
        v[idx] = last;
        mp[last] = idx;
        v.pop_back();
        mp.erase(val);
        return true;
    }
    
    int getRandom() {
        return v[rand() % v.size()];
    }
};
int main(){
    return 0;
}