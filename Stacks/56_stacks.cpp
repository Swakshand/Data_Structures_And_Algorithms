#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q)next smaller element in an array: https://www.codingninjas.com/studio/problems/next-smaller-element_1112581
//approach 1: brute force, no need to explain.

//approach 2: using stack: bcz when a particular element cant be the ans for its prev. element, then
//the element greater than that  element to its right, cant be the ans. very simple.
vector<int> nextSmallerElement(vector<int> &arr, int n){
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);
    for(int i=n-1; i>=0 ; i--){
        while(s.top() >= arr[i]){
            s.pop();
        }
        ans[i] = s.top(); //if, we have reached here, ans is stack ka top
        s.push(arr[i]);
    }
    return ans;
} //this logic was explained in video, and was accepted successfully

#include<bits/stdc++.h>
vector<int> nextSmallerElement(vector<int> &arr, int n){
    stack<int> s;
    s.push(-1);
    vector<int> ans(n,-1);
    for(int i=n-1; i>=0; i--){
        if(s.top() < arr[i]){
            ans[i]=s.top();
            s.push(arr[i]);
        }
        else{
            while(s.top() >= arr[i]) s.pop();
            ans[i]=s.top();
            s.push(arr[i]);
        }
    }
    return ans;
} //TC:O(N), SC:O(N)

#include<bits/stdc++.h>
vector<int> nextSmallerElement(vector<int> &arr, int n){
    stack<int> s;
    s.push(-1);
    int num;
    for(int i=n-1; i>=0; i--){
        if(s.top() < arr[i]){
            num = arr[i];
            arr[i] = s.top();
            s.push(num);
        }
        else{
            while(s.top() >= arr[i]) s.pop();
            num = arr[i];
            arr[i] = s.top();
            s.push(num);
        }
    }
    return arr;
} //TC:O(N), SC:O(N), but extra vector not used, ie, in place solution

//*************************************tough***************************************
//https://leetcode.com/problems/largest-rectangle-in-histogram/
//approach 1: brute force

//approach 2: using above question concept.
class Solution{
private:
    void pse(vector<int>& heights, vector<int> &prev_smaller_element, int n){
        stack<pair<int, int>> s;
        s.push({-1, -1});
        for(int i=0; i<n ; i++){
            while((s.top()).first >= heights[i]){
                s.pop();
            }
            prev_smaller_element[i] = (s.top()).second;
            s.push({heights[i], i});
        }
    }
    void nse(vector<int>& heights, vector<int> &next_smaller_element, int n){
        stack<pair<int, int>> s;
        s.push({-1, n});
        for(int i=n-1; i>=0 ; i--){
            while((s.top()).first >= heights[i]){
                s.pop();
            }
            next_smaller_element[i] = (s.top()).second;
            s.push({heights[i], i});
        }
    }
public:
    int largestRectangleArea(vector<int>& heights){
        long long ans=INT_MIN, n=heights.size(), area;
        if(n==1) return heights[0];
        vector<int> prev_smaller_element(n,-1);
        vector<int> next_smaller_element(n,n);
        pse(heights, prev_smaller_element, n);
        nse(heights, next_smaller_element, n);
        for(int i=0; i<n; i++){
            area=heights[i] * (next_smaller_element[i] - prev_smaller_element[i] - 1);
            ans=max(ans, area);
        }
        return ans;
    }
}; //brilliant work, better than 81%