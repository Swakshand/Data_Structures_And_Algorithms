#include<bits/stdc++.h>
using namespace std;
//***********************tough(best approach not intutive)***************************
//https://practice.geeksforgeeks.org/problems/the-celebrity-problem/1
//approach 1:(brute force acc. to me):
//we can make a vec<pair<int, int>> of size N. pair<int,int> : pair<kknowcount, knowncount>. So, we traverse the entire matrix, and if
//M[i][j]=1, then so vec[i].first++, and vec[j].second++. at the end, traverse the vector, and return the index whose knwcount=0, and knowncount=n-1, else return -1.
//TC:O(N*N), SC:O(N)

//approach 2:doing column-wise sum. Eg, if the sum if ith col is n-1, and the sum of ith row is 0, then i is celebrity.
//TC:O(N*N), SC:O(1)

//approach 3(Brute force): for every index from 0 to N-1, check evry row and column:
class Solution{
    private:
    bool checkrow(vector<vector<int>>& M, int n, int i){
        for(int j=0; j<n-1; j++){
            if(M[i][j] != M[i][j+1]) return false;
        }
        return true;
    }
    bool checkcol(vector<vector<int>> M, int n, int i){
        for(int j=0; j<n; j++){
            if((j!=i) and (M[j][i] != 1)){
                return false;
            }
        }
        return true;
    }
    public:
    int celebrity(vector<vector<int>>& M, int n){
        int celeb=-1;
        for(int i=0; i<n; i++){
            if(checkrow(M,n,i)){
                if(checkcol(M,n,i)){
                    return i;
                }
            }
        }
        return celeb;
    }
}; //brute force: O(N^2)-> bekaar approach

class solution{
    public:
    int celebrity(vector<vector<int>>& M, int n){
        stack<int> s;
        for(int i=0; i<n; i++) s.push(i);
        while(s.size() > 1){
            int p1=s.top();
            s.pop();
            int p2=s.top();
            s.pop();
            if(M[p1][p2]==1) s.push(p2);
            else s.push(p1);
        }
        int possible_celeb=s.top();
        for(int j=0; j<n; j++){
            if(M[possible_celeb][j]==1) return -1;
        }
        M[possible_celeb][possible_celeb]=1;
        for(int i=0; i<n; i++){
            if(M[i][possible_celeb]==0) return -1;
        }
        return possible_celeb;
    }
};
//best O(N) approach using stacks
//the best solution to this problem will be given by 2 pointer approach, we run a pointer from start, and another one from the end. The other concepts are exactly the same
int main(){
    return 0;
}

//************************VVVI****************************//
//https://practice.geeksforgeeks.org/problems/max-rectangle/1
//Max rectangle formed by only 1s
class solution{
    public:
    int maxArea(int M[MAX][MAX], int n, int m){
        int maxarea=0, length=0, breadth=2000;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(M[i][j]==1){
                    length++;
                    int k=i, onecount=0;
                    while((M[k][j]!=0) and ((k<=n))){
                        onecount++;
                        k++;
                    }
                    breadth=min(breadth, onecount);
                    maxarea=max(maxarea, (length*breadth));
                }
                else{
                    length=0;
                    breadth=2000;
                }
            }
            length=0;
            breadth=2000;
        }
        return maxarea;
    }
}; //this was my brute force approach, and a lot of testcases got passed by this. TC is O(N*N*M), which is vv. high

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
public:
    int maxArea(int M[MAX][MAX], int n, int m){
        int ans=0;
        vector<int> v(m, 0);
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(M[i][j]==0) v[j]=0;
                else v[j]+=M[i][j];
            }
            ans=max(ans, largestRectangleArea(v));
        }
        return ans;
    }
}; //any approach other than this will give TLE.