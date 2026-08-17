#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
void print(vector<int>& v){
    int n = v.size();
    for(int i=0; i<n; i++) cout<<v[i]<<" ";
    cout<<endl;
}
//Building and updating Segment Tree for range sum Queries:
void BuildST(int i, int l, int r, vector<int>& st, vector<int>& v){
    if(l == r){
        st[i] = v[l];
        return;
    }
    int mid = (l + r)/2;
    BuildST((2*i) + 1, l, mid, st, v);
    BuildST((2*i) + 2, mid + 1, r, st, v);
    st[i] = st[(2*i) + 1] + st[(2*i) + 2];
} //TC: O(2N) and SC: O(2N)
void UpdateST(vector<int>& st, int idx, int val, int i, int l, int r){ //Point Update
    if(l == r){
        st[i] = val;
        return;
    }
    int mid = (l + r)/2;
    if(idx <= mid) UpdateST(st, idx, val, (2*i) + 1, l, mid);
    else UpdateST(st, idx, val, (2*i) + 2, mid + 1, r);
    st[i] = st[(2*i) + 1] + st[(2*i) + 2];
} //TC: O(logN), as the height of ST is ceiling of log(N + 1)
int QueryST(vector<int>& st, int start, int end, int i, int l, int r){ //start and end are the query indices.
    if(r < start or l > end) return 0;
    else if(l >= start and r <= end) return st[i];
    else{
        int mid = (l + r)/2;
        int sum1 = QueryST(st, start, end, (2*i) + 1, l, mid);
        int sum2 = QueryST(st, start, end, (2*i) + 2, mid + 1, r);
        return (sum1 + sum2);
    }
} //TC: O(2*logN), as in the worst case, we need to go till the complete depth of left subtree to get the start index,
//and we need to go till the complete depth of right subtree to get the end index of the query.

//Must watch the 4th video of the series to get the mathematical proof of why taking an array of size 4N is safest to store a Segment Tree of an array of N nodes

//Q1: https://www.geeksforgeeks.org/problems/sum-of-query-ii5310/1
//Q2: https://www.geeksforgeeks.org/problems/range-minimum-query/1
//Q3: https://leetcode.com/problems/range-sum-query-mutable/

//Lazy Propagation (updating a range of indices):
void UpdateRange(vector<int>& st, vector<int>& lazy, int start, int end, int val, int i, int l, int r){
    if(lazy[i] != 0){
        st[i] += (r - l + 1)*lazy[i];
        if(l != r){
            lazy[(2*i) + 1] += lazy[i];
            lazy[(2*i) + 2] += lazy[i];
        }
        lazy[i] = 0;
    }
    if((r < start) or (l > end) or (l > r)) return;
    if((l >= start) and (r <= end)){
        st[i] += (r - l + 1)*val;
        if(l != r){
            lazy[(2*i) + 1] += val;
            lazy[(2*i) + 2] += val;
        }
        return;
    }
    int mid = (l + r)/2;
    UpdateRange(st, lazy, start, end, val, (2*i) + 1, l, mid);
    UpdateRange(st, lazy, start, end, val, (2*i) + 2, mid + 1, r);
    st[i] = st[(2*i) + 1] + st[(2*i) + 2];
} //TC: O(2*logN), as the height of tree is logN, which is a big improvement from NlogN, and SC: O(2*4*N).
int main(){
    // vector<int> v = {4, 1, 9, 2, 8, 10};
    vector<int> v = {7, 3, 8, 5, 9};
    vector<int> st(10, 0);
    BuildST(0, 0, 4, st, v);
    print(st);
    UpdateST(st, 1, 6, 0, 0, 4);
    print(st);
    cout<<QueryST(st, 1, 4, 0, 0, 4)<<endl;
    return 0;
}