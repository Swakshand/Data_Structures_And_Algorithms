#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q1) Two sum in a BST: https://www.naukri.com/code360/problems/two-sum-in-a-bst_1062631?leftPanelTab=0
//approach 1: Brute Force: We make a list of nodes, and then traverse the whole list for every node. TC:O(N^2), SC:O(N)

//another Brute Force approach: If root->data = n, then try searching for node = (target - n) in both left & right subtrees. Do this for all nodes.

//approach 2: Modification of Brute Force: Here we use two-ptr approach to traverse the list of nodes. TC: O(N), SC: O(N)
void inorder(BinaryTreeNode<int>* root, vector<int>& v){
    if(root == NULL) return;
    inorder(root->left, v);
    v.push_back(root->data);
    inorder(root->right, v);
}
bool twoSumInBST(BinaryTreeNode<int>* root, int target){
    vector<int> v;
    inorder(root, v);
    int n = v.size();
    int i=0, j=n-1;
    while(i < j){
        int sum = v[i] + v[j];
        if(sum == target) return true;
        else if(sum > target) j--;
        else i++;
    }
    return false;
}

//approach 3: Apply 2-ptr approach directly on BST.
// The idea is the same as the previous approach with space optimization, by applying the two-pointer technique on the given BST.
//In this approach, we will maintain a forward and a backward iterator that will iterate the BST in the order of in-order and
//reverse in-order traversal respectively using the two stacks, one maintaining the leftmost value of the BST, start, and one
//maintaining the rightmost value of BST, end. Now, using the two-pointer technique, we check if the sum of values at the start
//and end nodes are equal to the target. If they are equal to the target value, then return true. If the values are lesser than
//the target value, we make forward iterator point to the next element using stack, else if the values are greater than the
//target value, we make backward iterator point to the previous element using the second stack.
// At last, if we find no such two elements, then return false.

// Steps:
// Create two empty stacks start and end to store the nodes in normal inorder and reverse inorder traversal respectively.
// Take a node let’s say currNode and make it point to the root.
// While the currNode is not NULL, do:
// Push the currNode to start stack.
// currNode = currNode->left.
// After the loop is over, make currNode point to root again and while the currNode is not NULL, do:
// Push the currNode to end stack.
// currNode = currNode->right.
// While the top element of both the stacks are not equal, do:
// Create two variables val1 and val2 to store the top element of the stack start and end respectively.
// If the sum of val1 and val2 is equal to the target, then return true.
// If the sum of val1 and val2 is less than the target, then make the currNode point to the right child of the top element of
// the start stack and pop this node.
// While the currNode is not NULL, do:
// Push the currNode to start stack.
// currNode = currNode->left.
// Else if the sum of val1 and val2 is greater than the target, then make the currNode point to the left child of the top element
// of the end stack and pop this node.
// While the currNode is not NULL, do:
// Push the currNode to the end stack.
// currNode = currNode->right.
// Finally, return false, if we come out of the loop.
// Time Complexity: O(N) where N is the number of nodes in the given BST(Binary Search Tree). 
// In the worst case, we will be traversing each node of BST O(N). Hence, the overall time complexity will be O(N).
// Space Complexity: O(H) where H is the height of the given BST(Binary Search Tree).
// In the worst case, we are storing total elements equal to the height of BST in the stack. Hence, the overall space complexity is O(H).

bool twoSumInBST(BinaryTreeNode<int>* root, int target) {
    // It stores the iterators for starting and ending indices
    stack<BinaryTreeNode<int> *> start, end;
    // It initialises the starting operator
    BinaryTreeNode<int> *currNode = root;
    while(currNode != NULL){
        start.push(currNode);
        currNode = currNode->left;
    }
    // It initialises the ending operator
    currNode = root;
    while(currNode != NULL){
        end.push(currNode);
        currNode = currNode->right;
    }
    // Using the two-pointer technique.
    while (start.top() != end.top()){
        // It stores the values at starting and end node data
        int val1 = start.top()->data;
        int val2 = end.top()->data;
        // If the sum of values = target, return true
        if(val1 + val2 == target) return true;
        // If the sum of values < target, then move to the next greatest closer value.
        if(val1 + val2 < target){
            currNode = start.top()->right;
            start.pop();
            while (currNode != NULL){
                start.push(currNode);
                currNode = currNode->left;
            }
        }
        // If the sum of values > target value, then move to the next smallest closer value
        else{
            currNode = end.top()->left;
            end.pop();
            while (currNode != NULL){
                end.push(currNode);
                currNode = currNode->right;
            }
        }
    }
    // If no two nodes is found, return false.
    return false; 
}

//Q2) Normal BST To Balanced BST: https://www.naukri.com/code360/problems/normal-bst-to-balanced-bst_920472?leftPanelTab=0&leftPanelTabValue=PROBLEM 
//gaand phar diye 1st attempt me!
//approach (intuitive):
void solve(vector<int> l, TreeNode<int>* &root, vector<int> r){
    if(l.size()==0 and r.size()==0) return;
    if(l.size() > 0){
        int n1 = l.size();
        int l_mid = n1/2;
        TreeNode<int>* l_node = new TreeNode<int>(l[l_mid]);
        root->left = l_node;
        vector<int> l_l, l_r;
        for(int i=0; i<l_mid; i++) l_l.push_back(l[i]);
        for(int i=l_mid+1; i<n1; i++) l_r.push_back(l[i]);
        solve(l_l, l_node, l_r);
    }
    if(r.size() > 0){
        int n2 = r.size();
        int r_mid = n2/2;
        TreeNode<int>* r_node = new TreeNode<int>(r[r_mid]);
        root->right = r_node;
        vector<int> r_l, r_r;
        for(int i=0; i<r_mid; i++) r_l.push_back(r[i]);
        for(int i=r_mid+1; i<n2; i++) r_r.push_back(r[i]);
        solve(r_l, r_node, r_r);
    }
}
void inorder(TreeNode<int>* root, vector<int>& v){
    if(root == NULL) return;
    inorder(root->left, v);
    v.push_back(root->data);
    inorder(root->right, v);
}
TreeNode<int>* balancedBst(TreeNode<int>* root){
    vector<int> v;
    inorder(root, v);
    int n = v.size();
    int mid = n/2;
    TreeNode<int>* temp = new TreeNode<int>(v[mid]);
    vector<int> l, r;
    for(int i=0; i<mid; i++) l.push_back(v[i]);
    for(int i=mid+1; i<n; i++) r.push_back(v[i]);
    solve(l, temp, r);
    return temp;
}
//explore more approaches by seeing editorial of this Q.

//Q3) Flatten BST To A Sorted List: https://www.naukri.com/code360/problems/flatten-bst-to-a-sorted-list_1169459?leftPanelTab=0&leftPanelTabValue=PROBLEM 
//approach 1: make a vector<TreeNode<int>*> and store all nodes of inorder traversal
void inorder(TreeNode<int>* root, vector<TreeNode<int>*> &v){
    if(root == NULL) return;
    inorder(root->left, v);
    v.push_back(root);
    inorder(root->right, v);
}
TreeNode<int>* flatten(TreeNode<int>* root){
    vector<TreeNode<int>*> v;
    inorder(root, v);
    int n = v.size();
    for(int i=0; i<n-1; i++){
        v[i]->right = v[i+1];
        v[i]->left = NULL;
    }
    v[n-1]->right = NULL;
    v[n-1]->left = NULL;
    return v[0];
}

//approach 2: everything same, we just used vec<int> here
void inorder(TreeNode<int>* root, vector<int>& v){
    if(root == NULL) return;
    inorder(root->left, v);
    v.push_back(root->data);
    inorder(root->right, v);
}
TreeNode<int>* flatten(TreeNode<int>* root){
    vector<int> v;
    inorder(root, v);
    int n = v.size();
    TreeNode<int>* newnode = new TreeNode<int>(v[0]);
    TreeNode<int>* curr = newnode;
    for(int i=1; i<n; i++){
        TreeNode<int>* temp = new TreeNode<int>(v[i]);
        curr->right = temp;
        curr->left = NULL;
        curr = temp;
    }
    curr->right = NULL;
    curr->left = NULL;
    return newnode;
}

//Q4) Construct BT from Preorder traversal of a BST: https://www.naukri.com/code360/problems/preorder-traversal-to-bst_893111?leftPanelTab=0&leftPanelTabValue=PROBLEM
//approach 1: we use the same approach of takeinput and InsertintoBST in the intro lecture of BST, TC: O(N^2)

//approach 2: We can sort the preorder vec to get inorder vec, & then use the concept of construct BT from inorder & preorder. TC: O(NlogN)

//approach 3: Recursion: But only 10/11 TCs were passed.
BinaryTreeNode<int>* preorderToBST(vector<int> &preorder){
    int n = preorder.size();
    if(n == 0) return NULL;
    int position = n;
    BinaryTreeNode<int>* root = new BinaryTreeNode<int>(preorder[0]);
    for(int i=1; i<n; i++){
        if(preorder[i] > preorder[0]){
            position = i;
            break;
        }
    }
    vector<int> l, r;
    for(int i=1; i<position; i++) l.push_back(preorder[i]);
    for(int i=position; i<n; i++) r.push_back(preorder[i]);
    root->left = preorderToBST(l);
    root->right = preorderToBST(r);
    return root;
}

//approach 4: We followed the same approach in Q1 of prev video, that every node in a BST should have a range. TC :O(N) as every node is visited max 3 times.
BinaryTreeNode<int>* solve (vector<int> &preorder, int mini, int maxi, int &i){
    if(i >= preorder.size()) return NULL;
    if(preorder[i] < mini || preorder[i] > maxi) return NULL;
    BinaryTreeNode<int>* root = new BinaryTreeNode<int>(preorder[i++]);
    root->left = solve(preorder, mini, root->data, i);
    root->right = solve(preorder, root->data, maxi, i);
    return root;
}
BinaryTreeNode<int>* preorderToBST (vector<int> &preorder){
    int mini = INT_MIN;
    int maxi = INT_MAX;
    int i = 0;
    return solve(preorder, mini, maxi, i);
}

//approach 5: We can also solve this Q without using 'mini' variable, only with the help of maxi variable.

int main(){
    return 0;
}