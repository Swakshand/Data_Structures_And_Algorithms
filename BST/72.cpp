#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q1) Merge Two BSTs: https://www.naukri.com/code360/problems/h_920474?leftPanelTab=0&leftPanelTabValue=PROBLEM
//approach 1: Brute Force: We made inorder arrays of tree1 and tree2, and then used Merge Sorted Arrays: TC: O(N+M), SC: O(N+M)
//************VVVI Q****************
vi MergeSortedArrays(vi v1, vi v2){
    vi ans;
    int i = 0, j = 0, n = v1.size(), m = v2.size();
    while(i < n and j < m){
        if(v1[i] < v2[j]){ans.pb(v1[i]); i++;}
        else{ans.pb(v2[j]); j++;}
    }
    while(i < n){ans.pb(v1[i]); i++;}
    while(j < m){ans.pb(v2[j]); j++;}
    return ans;
}
void inorder(TreeNode* root, vi& v){
    if(root == NULL) return;
    inorder(root->left, v);
    v.pb(root->data);
    inorder(root->right, v);
}
vi mergeBST(TreeNode* root1, TreeNode* root2){
    vi v1;
    inorder(root1, v1);
    vi v2;
    inorder(root2, v2);
    vi ans = MergeSortedArrays(v1, v2);
    return ans;
}

//this can be further optimized to O(h1 + h2) SC. We can do this by rearranging all the pointsers of both trees, without using any extra space:
//approach 2:

int main(){
    return 0;
}