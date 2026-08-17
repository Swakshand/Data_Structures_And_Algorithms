#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://leetcode.com/problems/maximum-height-by-stacking-cuboids/
class Solution{
    public:
    int solverec(vector<vector<int>>& cuboids, int len, int wid){
        int l=0, w=0 ,h=0 ,i1=0 ,i2=0 ,i3=0 ,i4=0 ,i5=0 ,i6=0;
        for(int i=0; i<cuboids.size(); i++){
            l=cuboids[i][1];
            w=cuboids[i][2];
            h=cuboids[i][0];
            if((len==-1 and wid==-1) || (l<=len and w<=wid)){
                vector<int> v=cuboids[i];
                cuboids.erase(cuboids.begin()+i);
                i1 = h + solverec(cuboids,l,w);
                cuboids.insert(cuboids.begin()+i, v);
            }

            l=cuboids[i][2];
            w=cuboids[i][1];
            h=cuboids[i][0];
            if((len==-1 and wid==-1) || (l<=len and w<=wid)){
                vector<int> v=cuboids[i];
                cuboids.erase(cuboids.begin()+i);
                i2 = h + solverec(cuboids,l,w);
                cuboids.insert(cuboids.begin()+i, v);
            }

            l=cuboids[i][0];
            w=cuboids[i][2];
            h=cuboids[i][1];
            if((len==-1 and wid==-1) || (l<=len and w<=wid)){
                vector<int> v=cuboids[i];
                cuboids.erase(cuboids.begin()+i);
                i3 = h + solverec(cuboids,l,w);
                cuboids.insert(cuboids.begin()+i, v);
            }

            l=cuboids[i][2];
            w=cuboids[i][0];
            h=cuboids[i][1];
            if((len==-1 and wid==-1) || (l<=len and w<=wid)){
                vector<int> v=cuboids[i];
                cuboids.erase(cuboids.begin()+i);
                i4 = h + solverec(cuboids,l,w);
                cuboids.insert(cuboids.begin()+i, v);
            }

            l=cuboids[i][0];
            w=cuboids[i][1];
            h=cuboids[i][2];
            if((len==-1 and wid==-1) || (l<=len and w<=wid)){
                vector<int> v=cuboids[i];
                cuboids.erase(cuboids.begin()+i);
                i5 = h + solverec(cuboids,l,w);
                cuboids.insert(cuboids.begin()+i, v);
            }

            l=cuboids[i][1];
            w=cuboids[i][0];
            h=cuboids[i][2];
            if((len==-1 and wid==-1) || (l<=len and w<=wid)){
                vector<int> v=cuboids[i];
                cuboids.erase(cuboids.begin()+i);
                i6 = h + solverec(cuboids,l,w);
                cuboids.insert(cuboids.begin()+i, v);
            }
        }
        return max(i1, max(i2, max(i3, max(i4, max(i5, i6)))));
    }
    int maxHeight(vector<vector<int>>& cuboids){
        return solverec(cuboids,-1,-1);
    }
}; //brute force approach written by me, but gave incorrect outputs for some cases. TC wise very poor 

class Solution {
    private:
    int LargestSumSubsequence(int n, vector<vector<int>>& cuboids){
        vector<int> height;
        vector<int> length;
        vector<int> breadth;
        height.push_back(cuboids[0][2]);
        breadth.push_back(cuboids[0][0]);
        length.push_back(cuboids[0][1]);
        int index1=-1, index2=-1, index=-1;
        for(int i=1; i<n; i++){
            if((cuboids[i][0] >= breadth.back()) && (cuboids[i][1] >= length.back())){
                height.push_back(cuboids[i][2]);
                length.push_back(cuboids[i][1]);
                breadth.push_back(cuboids[i][0]);
            }
            else{
                index1=lower_bound(breadth.begin(), breadth.end(), cuboids[i][0]) - breadth.begin();
                index2=lower_bound(length.begin(), length.end(), cuboids[i][1]) - length.begin();
                index=min(index1, index2);
                if(cuboids[i][2] >= height[index]){
                    length[index]=cuboids[i][1];
                    breadth[index]=cuboids[i][0];
                    height[index]=cuboids[i][2];
                }
            }
        }
        int ans=0;
        for(int i=0; i<height.size(); i++) ans+=height[i];
        return ans;
    }
    public:
    int maxHeight(vector<vector<int>>& cuboids) {
        int n=cuboids.size();
        for(int i=0; i<n; i++){
            sort(cuboids[i].begin(), cuboids[i].end());
        }
        sort(cuboids.begin(), cuboids.end());
        return LargestSumSubsequence(n,cuboids);
    }
}; //logically absolutely correct code written by me, but gave incorrect answers(acc. to leetcode, not acc. to me) on some exceptional testcases

class Solution {
    private:
    bool check(vector<int> base, vector<int> newbox){
        if(newbox[0]<=base[0] and newbox[1]<=base[1] and newbox[2]<=base[2]) return true;
        return false;
    }
    int lss_so(int n, vector<vector<int>>& a){
        vector<int> next(n+1, 0);
        vector<int> curr(n+1, 0);
        for(int index=n-1; index>=0; index--){
            for(int prev=index-1; prev>=-1; prev--){
                int include=0, exclude=0;
                if(prev==-1 || check(a[index] , a[prev])){
                    include=a[index][2] + next[index+1];
                }
                exclude=next[prev+1];
                curr[prev+1] = max(include, exclude);
            }
            next=curr;
        }
        return next[0];
    }
    public:
    int maxHeight(vector<vector<int>>& cuboids) {
        int n=cuboids.size();
        for(int i=0; i<n; i++){
            sort(cuboids[i].begin(), cuboids[i].end());
        }
        sort(cuboids.begin(), cuboids.end());
        return lss_so(n,cuboids);
    }
}; //solution provided in video
int main(){
    // vector<int> v;
    // for(int i=1; i<=10; i++) v.push_back(i);
    // int num=v[4];
    // v.erase(v.begin()+4);
    // for(int i=0; i<v.size(); i++) cout<<v[i]<<" ";
    // cout<<endl;
    // v.insert(v.begin()+4, num);
    // for(int i=0; i<v.size(); i++) cout<<v[i]<<" ";
    // cout<<endl;

    // vector<vector<int>> vec;
    // vector<int> v;
    // v.push_back(38);
    // v.push_back(25);
    // v.push_back(45);
    // vec.push_back(v);
    // v.clear();
    // v.push_back(76);
    // v.push_back(35);
    // v.push_back(3);
    // vec.push_back(v);
    // for(int i=0; i<2; i++){
    //     sort(vec[i].begin(), vec[i].end());
    // }
    // sort(vec.begin(), vec.end());
    // for(int i=0; i<2; i++){
    //     for(int j=0; j<3; j++){
    //         cout<<vec[i][j]<<endl;
    //     }
    // }
    return 0;
}


class Solution {
    private:
    int solverec(vector<vector<int>>& cuboids, int n, int index, int width, int length, int height){
        if(index < 0) return 0;
        int include = 0, exclude = 0;
        if((cuboids[index][0] <= width and cuboids[index][1] <= length and cuboids[index][2] <= height) or (cuboids[index][1] <= width and cuboids[index][0] <= length and cuboids[index][2] <= height)){
            include = cuboids[index][2] + solverec(cuboids, n, index-1, cuboids[index][0], cuboids[index][1], cuboids[index][2]);
        }
        exclude = solverec(cuboids, n, index-1, width, length, height);
        return max(include, exclude);
    }
    int solvemem(vector<vector<int>>& cuboids, int n, int index, int width, int length, int height, map<vector<int>, int>& dp){
        if(index < 0) return 0;
        if(dp[{index, width, length, height}] != 0) return dp[{index, width, length, height}];
        int include = 0, exclude = 0;
        if((cuboids[index][0] <= width and cuboids[index][1] <= length and cuboids[index][2] <= height) or (cuboids[index][1] <= width and cuboids[index][0] <= length and cuboids[index][2] <= height)){
            include = cuboids[index][2] + solvemem(cuboids, n, index-1, cuboids[index][0], cuboids[index][1], cuboids[index][2], dp);
        }
        exclude = solvemem(cuboids, n, index-1, width, length, height, dp);
        dp[{index, width, length, height}] = max(include, exclude);
        return dp[{index, width, length, height}];
    }
    public:
    int maxHeight(vector<vector<int>>& cuboids) {
        int n = cuboids.size();
        for(int i=0; i<n; i++) sort(cuboids[i].begin(), cuboids[i].end());
        sort(cuboids.begin(), cuboids.end());
        // return solverec(cuboids, n, n-1, INT_MAX, INT_MAX, INT_MAX);
        map<vector<int>, int> dp;
        return solvemem(cuboids, n, n-1, INT_MAX, INT_MAX, INT_MAX, dp);
    }
}; //solution written by me and accepted on leetcode with 6% better TC.