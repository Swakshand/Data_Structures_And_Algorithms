#include<bits/stdc++.h>
using namespace std;
//https://leetcode.com/problems/trapping-rain-water/?envType=study-plan-v2&envId=top-interview-150
//Code written by me, faster than 20%, and accepted:
class Solution {
private:
    int findwater(vector<int>& height, int pos1, int pos2, vector<bool>& istaken){
        istaken[pos1] = 1;
        istaken[pos2] = 1;
        if(abs(pos1 - pos2) == 1) return 0;
        int ans = 0;
        if(pos2 < pos1){
            for(int i=pos2+1; i<pos1; i++){
                if(istaken[i]) break;
                ans += (height[pos2] - height[i]);
                istaken[i] = 1;
            }
        }
        else{
            for(int i=pos2-1; i>pos1; i--){
                if(istaken[i]) break;
                ans += (height[pos2] - height[i]);
                istaken[i] = 1;
            }
        }
        return ans;
    }
public:
    int trap(vector<int>& height) {
        int n = height.size(), ans = 0;
        if(n <= 2) return 0;
        vector<pair<int, int>> v;
        for(int i=0; i<n; i++) v.push_back({height[i], i});
        sort(v.begin(), v.end(), greater<pair<int, int>>());
        vector<bool> istaken(n, 0);
        int pos1 = v[0].second, pos2 = v[1].second;
        ans += findwater(height, pos1, pos2, istaken);
        for(int i=2; i<n; i++){
            pos1 = v[i - 1].second;
            pos2 = v[i].second;
            if(!istaken[pos2]) ans += findwater(height, pos1, pos2, istaken);
        }
        return ans;
    }
};

//Some more solutions: https://leetcode.com/problems/trapping-rain-water/solutions/6808125/simple-solution-with-just-two-additional-arrays-in-c/?envType=study-plan-v2&envId=top-interview-150
//https://leetcode.com/problems/trapping-rain-water/solutions/4158470/3-lines-solution-with-explaination/?envType=study-plan-v2&envId=top-interview-150
//https://leetcode.com/problems/trapping-rain-water/solutions/5126477/video-keep-max-height-on-the-both-side/?envType=study-plan-v2&envId=top-interview-150

int main(){
    return 0;
}