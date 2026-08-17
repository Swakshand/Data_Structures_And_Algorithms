#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
class BinaryTreeNode{
    public : 
    int data;
    BinaryTreeNode* left;
    BinaryTreeNode* right;

    BinaryTreeNode(int data){
        this -> data = data;
        left = NULL;
        right = NULL;
    }
};

//Q1) Partial BST or not: https://www.naukri.com/code360/problems/validate-bst_799483?leftPanelTab=0 
//approach 1: find the Inorder traversal, and if it is sorted, then the BST is valid partial BST. TC:O(N) and SC:O(1) or O(N)

//approach 2: resursion: every left subtree & right subtree must be a valid BST and must lie within some range of values
//We could also remove ans variable. Still correct ans will be given. //TC:O(N) and SC:O(H)
bool solve(BinaryTreeNode* root, int left_parent_data, int right_parent_data){
    if(root == NULL) return true;
    bool l = false, r = false, ans = false;
    if(root->data >= left_parent_data and root->data <= right_parent_data){
        ans = true;
        l = solve(root->left, left_parent_data, root->data);
        r = solve(root->right, root->data, right_parent_data);
        return (ans and l and r);
    }
    return false;
}
bool validateBST(BinaryTreeNode* root){
    return solve(root, INT_MIN, INT_MAX);
}

//Find K-th smallest Element in BST: https://www.naukri.com/code360/problems/find-k-th-smallest-element-in-bst_1069333?leftPanelTab=0&leftPanelTabValue=PROBLEM 
//approach 1: Brute Force: Find inorder traversal and store it in vector v, then return v[k-1]. TC: O(N), SC: O(N)
void inorder(BinaryTreeNode* root, vector<int>& v){
    if(root == NULL) return;
    inorder(root->left, v);
    v.push_back(root->data);
    inorder(root->right, v);
}
int kthSmallest(BinaryTreeNode* root, int k){
    vector<int> v;
    inorder(root, v);
    if(k > v.size()) return -1;
    return v[k-1];
}

//approach 2: we can also do this without using a vector, by using a couple of variables. //TC: O(N) & SC: O(H)
void inorderr(BinaryTreeNode* root, int k, int& ans, int& count){
    if(root == NULL) return;
    inorderr(root->left, k, ans, count);
    count += 1;
    if(count == k) ans = root->data;
    inorderr(root->right, k, ans, count);
}
int kthSmallest(BinaryTreeNode* root, int k){
    int ans = -1, count = 0;
    inorderr(root, k, ans, count);
    return ans;
}

//approach 3: we can further optimize the above code by using bool found, that will only run the fn, till count != k. //TC: O(k) & SC: O(H)

//approach 4: Using Morris Traversal, in const space.

//Q3) Predecessor And Successor In BST: https://www.naukri.com/code360/problems/_893049?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0&leftPanelTabValue=PROBLEM 
//approach 1: Brute force: make a vec of inorder using Inorder or Morris traversal. Then return the prev element and next element of given node. TC:O(N), SC:O(N)

//approach 2: predecessor is the largest element in the left subtree, & successor is smallest element in right subtree. So, we find the node and apply this logic
//TC:O(N) & SC:O(1) if we do iteratively.

//approach 3:
void find_predecessor(BinaryTreeNode* root, int key, int& pred){
    if(root == NULL) return;
    if(root->data < key){
        pred = root->data;
        find_predecessor(root->right, key, pred);
    }
    else find_predecessor(root->left, key, pred);
}
void find_successor(BinaryTreeNode* root, int key, int& succ){
    if(root == NULL) return;
    if(root->data > key){
        succ = root->data;
        find_successor(root->left, key, succ);
    }
    else find_successor(root->right, key, succ);
}
pair<int, int> predecessorSuccessor(BinaryTreeNode* root, int key){
    pair<int, int> ans;
    int pred = -1, succ = -1;
    find_predecessor(root, key, pred);
    ans.first = pred;
    find_successor(root, key, succ);
    ans.second = succ;
    return ans;
}

//approach 4: iterative approach: TC: O(N) & SC: O(1)
int min_value(BinaryTreeNode* root){
    BinaryTreeNode* temp = root;
    while(temp->left != NULL) temp = temp->left;
    return temp->data;
}
int max_value(BinaryTreeNode* root){
    BinaryTreeNode* temp = root;
    while(temp->right != NULL) temp = temp->right;
    return temp->data;
}
pair<int, int> predecessorSuccessor(BinaryTreeNode* root, int key){
    pair<int, int> ans;
    BinaryTreeNode* temp = root;
    int pred = -1, succ = -1;
    while(temp != NULL){
        if(key > temp->data){
            pred = temp->data;
            temp = temp->right;
        }
        else if(key < temp->data){
            succ = temp->data;
            temp = temp->left;
        }
        else{
            pred = max_value(temp->left);
            succ = min_value(temp->right);
        }
    }
    return ans;
}

//Q4) LCA of Two Nodes In A BST: https://www.naukri.com/code360/problems/lca-in-a-bst_981280?leftPanelTab=0 
//approach 1: Follow the same approach as BT.

//approach 2: code is self explanatory. TC: O(N) & SC :O(H)
BinaryTreeNode* LCAinaBST(BinaryTreeNode* root, BinaryTreeNode* P, BinaryTreeNode* Q){
    if(root == NULL) return NULL;
    BinaryTreeNode* ans;
    if(root->data < P->data and root->data < Q->data) ans = LCAinaBST(root->right, P, Q);
    else if(root->data > P->data and root->data > Q->data) ans = LCAinaBST(root->left, P, Q);
    else return root;
    return ans;
}

//approach 3: iterative approach: TC:O(N) & SC:O(1)
BinaryTreeNode* LCAinaBST(BinaryTreeNode* root, BinaryTreeNode* P, BinaryTreeNode* Q){
    while(root != NULL){
        if(root->data < P->data && root->data < Q->data) root = root->right;
        else if(root->data > P->data && root->data > Q->data) root = root->left;
        else return root;
    }
}

int main(){
    return 0;
}