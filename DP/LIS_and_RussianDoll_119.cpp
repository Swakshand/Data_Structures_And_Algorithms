#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://practice.geeksforgeeks.org/problems/longest-increasing-subsequence-1587115620/1

//This exact same question was accepted on leetcode
class Solution{
    private:
    int lis_rec(int index, int a[], int n){
        int ans=1;
        for(int i=index+1; i<n; i++){
            if(a[i] > a[index]){
                ans=max(ans, 1+lis_rec(i, a, n));
            }
        }
        return ans;
    }
    int lis_mem(int index, int a[], int n, vector<int>& dp){
        if(dp[index]!=-1) return dp[index];
        int ans=1;
        for(int i=index+1; i<n; i++){
            if(a[i] > a[index]){
                ans=max(ans, 1+lis_mem(i, a, n, dp));
            }
        }
        dp[index]=ans;
        return dp[index];
    }
    public:
    int longestSubsequence(int n, int a[]){
        int ans=1;
        // for(int i=0; i<n; i++){
        //     ans=max(ans, lis_rec(i,a,n));
        // }
        
        vector<int> dp(n, -1);
        for(int i=0; i<n-ans; i++){
            ans=max(ans, lis_mem(i,a,n,dp));
        }
        return ans;
    }
}; //1104/1120 Testcases got passed, then TLE

class Solution{
    public:
    int lss_tab(int a[], int n){
        vector<vector<int>> dp(n, vector<int>(n+1, -1));
        for(int index=n-1; index>=0; index--){
            for(int prev_largest_num_index=n-1; prev_largest_num_index >= -1; prev_largest_num_index--){
                int include=0, exclude=0;
                if(prev_largest_num_index == -1){
                    include = 1+dp[index+1][index+1];
                    exclude = dp[index+1][0];
                }
                else{
                    if(a[index] > a[prev_largest_num_index]){
                        include = 1+dp[index+1][index+1];
                    }
                    exclude = dp[index+1][prev_largest_num_index+1];
                }
                dp[index][prev_largest_num_index+1]=max(include, exclude);
            }
        }
        int ans=-1;
        for(int i=0; i<n; i++){
            ans=max(ans, dp[i][0]);
        }
        return ans;
    } //this gave seg. fault(dont know why)
    int lss_mem(int a[], int n, int index, int prev_largest_num_index, vector<vector<int>>& dp){
        if(index>=n) return 0;
        if(dp[index][prev_largest_num_index+1] != -1) return dp[index][prev_largest_num_index+1];
        int include=0, exclude=0;
        if(prev_largest_num_index == -1){
            include = 1+lss_mem(a, n, index+1, index, dp);
            exclude = lss_mem(a, n, index+1, -1, dp);
        }
        else{
            if(a[index] > a[prev_largest_num_index]){
                include = 1+lss_mem(a,n,index+1,index,dp);
            }
            exclude = lss_mem(a,n,index+1,prev_largest_num_index,dp);
        }
        dp[index][prev_largest_num_index+1] = max(include, exclude);
        return dp[index][prev_largest_num_index+1];
    }
    int lss_rec(int a[], int n, int index, int prev_largest_num_index){
        if(index>=n) return 0;
        int include=0, exclude=0;
        if(prev_largest_num_index == -1){
            include = 1+lss_rec(a, n, index+1, index);
            exclude = lss_rec(a, n, index+1, -1);
        }
        else{
            if(a[index] > a[prev_largest_num_index]){
                include = 1+lss_rec(a,n,index+1,index);
            }
            exclude = lss_rec(a,n,index+1,prev_largest_num_index);
        }
        return max(include, exclude);
    }
    int longestSubsequence(int n, int a[]){
        // return lss_rec(a,n,0,-1);
        
        // vector<vector<int>> dp(n, vector<int>(n+1, -1));
        // return lss_mem(a,n,0,-1,dp);
        
        return lss_tab(a,n);
    }
}; //code written by me, logically absolutely correct, but 1032/1120 testcases were passed


class Solution{
    public:
    int lss_rec(int a[], int n, int index, int prev){
        if(index==n) return 0;
        int include=0, exclude=0;
        if(prev==-1 || a[index]>a[prev]){
            include=1+lss_rec(a,n,index+1,index);
        }
        exclude=lss_rec(a,n,index+1,prev);
        return max(include, exclude);
    }
    int lss_mem(int a[], int n, int index, int prev, vector<vector<int>> &dp){
        if(index==n) return 0;
        if(dp[index][prev+1] != -1) return dp[index][prev+1];
        int include=0, exclude=0;
        if(prev==-1 || a[index]>a[prev]){
            include=1+lss_mem(a,n,index+1,index,dp);
        }
        exclude=lss_mem(a,n,index+1,prev,dp);
        dp[index][prev+1]=max(include, exclude);
        return dp[index][prev+1];
    } //1029/1120 testcases were passed
    //TC:O(N^2) and SC:O(N^2)
    int lss_tab(int a[], int n){
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        for(int index=n-1; index>=0; index--){
            for(int prev=index-1; prev>=-1; prev--){
                int include=0, exclude=0;
                if(prev==-1 || a[index]>a[prev]){
                    include=1+dp[index+1][index+1];
                }
                exclude=dp[index+1][prev+1];
                dp[index][prev+1] = max(include, exclude);
            }
        }
        return dp[0][0];
    } //1053/1120 tesrcases passed
    //TC:O(N^2) and SC:O(N^2)
    int lss_so(int a[], int n){
        vector<int> next(n+1, 0);
        vector<int> curr(n+1, 0);
        for(int index=n-1; index>=0; index--){
            for(int prev=index-1; prev>=-1; prev--){
                int include=0, exclude=0;
                if(prev==-1 || a[index]>a[prev]){
                    include=1+next[index+1];
                }
                exclude=next[prev+1];
                curr[prev+1] = max(include, exclude);
            }
            next=curr;
        }
        return next[0];
    } //1071/1120 tesrcases passed
    //TC:O(N^2) and SC:O(N)
    int longestSubsequence(int n, int a[]){
        // return lss_rec(a,n,0,-1);
        
        // vector<vector<int>> dp(n, vector<int>(n+1, -1));
        // return lss_mem(a,n,0,-1,dp);
        
        // return lss_tab(a,n);
        return lss_so(a,n);
    }
}; //solution provided in video

//This Q was not accepted bcz required TC was O(N*logN). Now we solve this by DP + Binary Search
class Solution{
    public:
    int longestSubsequence(int n, int a[]){
        vector<int> v;
        v.push_back(a[0]);
        int index=-1;
        for(int i=1; i<n; i++){
            if(a[i] > v.back()) v.push_back(a[i]);
            else{
                index=lower_bound(v.begin(), v.end(), a[i]) - v.begin();
                v[index]=a[i];
            }
        }
        return v.size();
    }
}; //O(N*logN) solution, as TC of lower_bound function is O(logN), and worst case SC:O(N)

//https://leetcode.com/problems/russian-doll-envelopes/
class Solution{
    private:
    int longestSubsequence(int n, vector<int> a){
        vector<int> v;
        v.push_back(a[0]);
        int index=-1;
        for(int i=1; i<n; i++){
            if(a[i] > v.back()){
                v.push_back(a[i]);
            }
            else{
                index=lower_bound(v.begin(), v.end(), a[i]) - v.begin();
                v[index]=a[i];
            }
        }
        return v.size();
    }
public:
    int maxEnvelopes(vector<vector<int>>& envelopes){
        vector<int> height;
        vector<int> width;
        sort(envelopes.begin(), envelopes.end());
        int n=envelopes.size();
        for(int i=0; i<n; i++) width.push_back(envelopes[i][0]);
        for(int i=0; i<n; i++) height.push_back(envelopes[i][1]);
        for(int i=0; i<n; i++){
            int num=width[i], j=i+1, count=1;
            while(j<n and width[j]==num){
                count++;
                j++;
            }
            if(count>=2 and (i+count)<=n){
                sort(height.begin()+i , height.begin()+i+count , greater<int>());
                i=i+count-1;
            }
        }
        return longestSubsequence(n, height);
    }
}; //accepted with 15% faster. The logic of reverse sorting of height vector, where widths of envelope were same, could have been a lot better
int main(){
    // vector<int> v;
    // for(int i=1; i<10; i++) v.push_back(2*i);
    // int index=lower_bound(v.begin(), v.end(), 0) - v.begin();
    // cout<<v[index]<<endl;
    return 0;
}


//code of LIS written by me using dp, but only 64/1120 TCs passed, the TLE:
class Solution{
    private:
    int solverec(int a[], int n, int index, int prev){
        if(index >= n) return 0;
        int exclude = solverec(a, n, index+1, prev);
        int include = INT_MIN;
        if(a[index] > prev){
            prev = a[index];
            include = 1 + solverec(a, n, index+1, prev);
        }
        return max(include, exclude);
    }
    int solvemem(int a[], int n, int index, int prev, map<pair<int, int>, int>& dp){
        if(index >= n) return 0;
        if(dp[{index, prev+1}] != 0) return dp[{index, prev+1}];
        int exclude = solvemem(a, n, index+1, prev, dp);
        int include = INT_MIN, newprev = 0;
        if(a[index] > prev){
            newprev = a[index];
            include = 1 + solvemem(a, n, index+1, newprev, dp);
        }
        dp[{index, prev+1}] = max(include, exclude);
        return dp[{index, prev+1}];
    }
    public:
    int longestSubsequence(int n, int a[]){
        // return solverec(a, n, 0, -1);
        map<pair<int, int>, int> dp;
        return solvemem(a, n, 0, -1, dp);
    }
};