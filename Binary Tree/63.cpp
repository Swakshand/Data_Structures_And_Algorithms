#include<bits/stdc++.h>
#include<algorithm>
using namespace std;

struct Node{
    int data;
    struct Node* left;
    struct Node* right;

    Node(int x){
        data = x;
        left = right = NULL;
    }
};

//to find the height of a binary tree
//height of a binary tree is no. of nodes in the longest path between a root node and a leaf node.
class Solution{
    private:
    void inorder(struct Node* root, int ans, int &maxi){
        if(root==NULL) return;
        else{
            ans+=1;
            maxi=max(maxi, ans);
            inorder(root->left, ans, maxi);
            inorder(root->right, ans, maxi);
        }
    }
    public:
    int height(struct Node* node){
        int maxi=0;
        if(node==NULL) return maxi;
        inorder(node,0,maxi);
        return maxi;
    }
};

//the best possible recursive solution:
class Solution{
    private:
    int findheight(struct Node* root){
        if(root==NULL) return 0;
        int h1=findheight(root->left);
        int h2=findheight(root->right);
        int ans=max(h1, h2);
        return (ans+1);
    }
    public:
    int height(struct Node* node){
        return findheight(node);
    }
}; //TC is O(N), ans SC is O(max height) or O(N) in the worst case

//https://practice.geeksforgeeks.org/problems/diameter-of-binary-tree/1
//Find Diameter of a Binary Tree
//approach 1: we go at every node, and check the max possible diameter passing thru "that" node. We do this by measuring the left height, and right height, and adding them
class Solution{
    private:
    int findheight(Node* root){
        if(root == NULL) return 0;
        int h1 = findheight(root->left);
        int h2 = findheight(root->right);
        return (max(h1, h2) + 1);
    }
    void solve(Node* root, int &dia){
        if(root == NULL) return;
        int h1 = findheight(root->left);
        int h2 = findheight(root->right);
        dia = max(dia, h1 + h2 + 1);
        solve(root->left, dia);
        solve(root->right, dia);
    }
    public:
    int diameter(Node* root){
        int dia = -1;
        solve(root, dia);
        return dia;
    }
}; //gave TLE: 436/1312 cases passed

//approach 2: optimized approach 1 with dp:
class Solution{
    private:
    int findheight(Node* root, map<Node*, int>& m){
        if(root == NULL) return 0;
        if(m[root] != 0) return m[root];
        int h1 = findheight(root->left, m);
        int h2 = findheight(root->right, m);
        m[root] = (max(h1, h2) + 1);
        return m[root];
    }
    void solve(Node* root, int &dia, map<Node*, int>& m){
        if(root == NULL) return;
        int h1 = findheight(root->left, m);
        int h2 = findheight(root->right, m);
        dia = max(dia, h1 + h2 + 1);
        solve(root->left, dia, m);
        solve(root->right, dia, m);
    }
    public:
    int diameter(Node* root){
        int dia = -1;
        map<Node*, int> m;
        solve(root, dia, m);
        return dia;
    }
}; //TLE: 176/1312 caese passed.

//approach 3: just added one more line in code of Q1, find max height.
class Solution{
    private:
    int solve(Node* root, int &dia){
        if(root == NULL) return 0;
        int h1 = solve(root->left, dia);
        int h2 = solve(root->right, dia);
        dia = max(dia, h1 + h2 + 1);
        return (max(h1, h2) + 1);
    }
    public:
    int diameter(Node* root){
        int dia = -1;
        int not_interested = solve(root, dia);
        return dia;
    }
}; //one of the optimal approaches.

//approach 4: another brute force approach: We have 3 options: either max dia is from left subtree,
//or max dia is from right subtree, or it passes thru the root node:
class Solution{
    private:
    int maxheight(Node* root){
        int ans;
        if(root==NULL) return 0;
        int h1=maxheight(root->left);
        int h2=maxheight(root->right);
        ans=max(h1, h2) + 1;
        return ans;
    }
    public:
    int diameter(Node* root){
        int ans;
        if(root==NULL) return 0;
        int ans1=diameter(root->left);
        int ans2=diameter(root->right);
        int h1=maxheight(root->left);
        int h2=maxheight(root->right);
        int ans3=h1+h2+1;
        ans=max(ans1, max(ans2, ans3));
        return ans;
    }
}; //but this gave TLE as its complexity is O(N^2), as TC of both functions is O(N) individually. we must optimize it!

//approach 5: optimization of above approach: if we can remove height from above approach, it can be O(N). So, we return 2 things at every node:
//max diameter, and height
class Solution{
    private:
    pair<int, int> dia(Node* root){
        pair<int, int> ans;
        if(root==NULL){
            ans=make_pair(0, 0);
            return ans;
        }
        pair<int, int> left=dia(root->left);
        pair<int, int> right=dia(root->right);
        int ans1=left.first;
        int ans2=right.first;
        int ans3=left.second + right.second + 1;
        
        int width=max(ans1, max(ans2, ans3));
        int height=max(left.second, right.second) + 1;
        ans.first=width;
        ans.second=height;
        return ans;
    }
    public:
    int diameter(Node* root){
        pair<int, int> ans=dia(root);
        return ans.first;
    }
}; //best possible O(N) solution. SC: O(height) and in worst case, O(N).

//https://practice.geeksforgeeks.org/problems/check-for-balanced-tree/1
//Check for balanced tree
//approach 1: Brute Force:
class Solution{
    private:
    int height(Node* root){
        if(root==NULL) return 0;
        int h1=height(root->left);
        int h2=height(root->right);
        int ans=max(h1, h2);
        return (ans+1);
    }
    public:
    bool isBalanced(Node* root){
        if(root==NULL) return true;
        bool left=isBalanced(root->left);
        bool right=isBalanced(root->right);
        bool checkheight;
        if(abs(height(root->left) - height(root->right)) <= 1) checkheight=true;
        else checkheight=false;
        if(left==true and right==true and checkheight==true) return true;
        return false;
    }
}; //brute froce approach, ie, to check if left subtree is balanced, right subtree is balanced, and difference between maxheight of left and right parts is not more than 1. This is O(N^2)

//approach 2: O(N) in TC: We make a fn. that return 2 things at every node, first-the height of its subtree, and whether that subtree is balanced or not
//rest code is self explanatory.
class Solution{
    private:
    pair<int, bool> solve(Node* root){
        if(root == NULL) return make_pair(0, true);
        pair<int, bool> left = solve(root->left);
        if(left.second == false) return left;
        pair<int, bool> right = solve(root->right);
        if(right.second == false) return right;
        if(abs(left.first - right.first) > 1) return make_pair(0, false);
        int height = max(left.first, right.first) + 1;
        return make_pair(height, true);
    }
    public:
    bool isBalanced(Node *root){
        pair<int, bool> ans = solve(root);
        return ans.second;
    }
}; //optimal O(N) solution written by me.

//Check if 2 given trees are identical or not(V. V. easy):
class Solution{
    public:
    bool isIdentical(Node *r1, Node *r2){
        if(r1==NULL and r2==NULL) return true;
        if(r1==NULL or r2==NULL) return false;
        bool left = isIdentical(r1->left, r2->left);
        if(!left) return left;
        bool right = isIdentical(r1->right, r2->right);
        if(!right) return right;
        if(r1->data == r2->data) return true;
        return false;
    }
};

//***********************good question*************************
//Sum Tree: https://practice.geeksforgeeks.org/problems/sum-tree/1
//approach 1:
class Solution{
    private:
    pair<bool, int> check(Node* root){
        pair<bool, int> ans;
        if(root->left==NULL and root->right==NULL){
            ans=make_pair(true, root->data);
            return ans;
        }
        else if(root->left!=NULL and root->right!=NULL){
            pair<bool, int> left=check(root->left);
            if(left.first == false) return left;
            pair<bool, int> right=check(root->right);
            if(right.first == false) return right;
            if(root->data == left.second + right.second){
                ans=make_pair(true, left.second + right.second + root->data);
                return ans;
            }
            else{
                ans=make_pair(false, -1);
                return ans;
            }
        }
        else if(root->left==NULL and root->right!=NULL){
            pair<bool, int> right=check(root->right);
            if(right.first == false) return right;
            if(root->data == right.second){
                ans=make_pair(true, right.second + root->data);
                return ans;
            }
            else{
                ans=make_pair(false, -1);
                return ans;
            }
        }
        else{
            pair<bool, int> left=check(root->left);
            if(left.first == false) return left;
            if(root->data == left.second){
                ans=make_pair(true, left.second + root->data);
                return ans;
            }
            else{
                ans=make_pair(false, -1);
                return ans;
            }
        }
    }
    public:
    bool isSumTree(Node* root){
        pair<bool, int> ans=check(root);
        return ans.first;
    }
}; //best O(N) approach written by me, and 100% correct

//a more cleaner code is:
class Solution{
    public:
    pair<bool,int> isSumTreeFast(Node* root){
        if(root == NULL) {
            pair<bool,int> p = make_pair(true, 0);
            return p;
        }
        if(root->left == NULL && root->right == NULL ) {
            pair<bool,int> p = make_pair(true, root->data);
            return p;
        }
        pair<bool,int> leftAns = isSumTreeFast(root->left);
        pair<bool,int> rightAns = isSumTreeFast(root->right);
        bool isLeftSumTree = leftAns.first;
        bool isRightSumTree = rightAns.first;
        int leftSum = leftAns.second;
        int rightSum = rightAns.second;
        bool condn = root->data == leftSum + rightSum;
        
        pair<bool, int> ans;
        if(isLeftSumTree && isRightSumTree && condn) {
            ans.first = true;
            ans.second = root->data + leftSum + rightSum ;
        }
        else ans.first = false;
        return ans;
    }
    bool isSumTree(Node* root){
        return isSumTreeFast(root).first;
    }
};

//approach 2: best possible approach acc. to me
class Solution{
    private:
    bool solve(Node* root, map<Node*, bool>& isLeaf){
        if(root == NULL) return true;
        if(root->left==NULL and root->right==NULL){
            isLeaf[root] = true;
            return true;
        }
        bool left = solve(root->left, isLeaf);
        if(!left) return left;
        bool right = solve(root->right, isLeaf);
        if(!right) return right;
        int leftsum = 0, rightsum = 0;
        if(root->left != NULL){
            if(isLeaf[root->left]) leftsum = root->left->data;
            else leftsum = 2 * root->left->data;
        }
        if(root->right != NULL){
            if(isLeaf[root->right]) rightsum = root->right->data;
            else rightsum = 2 * root->right->data;
        }
        if(root->data == (leftsum + rightsum)) return true;
        return false;
    }
    public:
    bool isSumTree(Node* root){
        map<Node*, bool> isLeaf;
        return solve(root, isLeaf);
    }
}; //best recursive solution.
int main(){
    return 0;
}