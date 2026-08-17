#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q1) Kth Smallest element in array: https://www.geeksforgeeks.org/problems/kth-smallest-element5635/1
//approach 1: Brute force: sort the vector and return (k-1)th element. TC: O(NlogN)
class Solution{
    public:
    // arr : given array
    // l : starting index of the array i.e 0
    // r : ending index of the array i.e size-1
    // k : find kth smallest element and return using this function
    int kthSmallest(int arr[], int l, int r, int k){
        vector<int> v;
        for(int i=0; i<=r; i++) v.push_back(arr[i]);
        sort(v.begin(), v.end());
        return v[k-1];
    }
};

//approach 2: Make a priority queue of size k, & push the first k elements in it. Then for next n-k elements, if the element is smaller
//than q.top(), then delete q.top() and push that element into it. At the end, we will have kth smallest element as q.top().
//If we had to find kth largest element, we use min heap PQ. TC: O(NlogN), SC: O(k)
int kthSmallest(int arr[], int l, int r, int k){
    priority_queue<int> pq;
    for(int i=0; i<k; i++) pq.push(arr[i]);
    for(int i=k; i<=r; i++){
        if(arr[i] < pq.top()){
            pq.pop();
            pq.push(arr[i]);
        }
    }
    return pq.top();
}

//Q2) Is Binary Tree Heap: https://www.geeksforgeeks.org/problems/is-binary-tree-heap/1
//We need to check 2 things: if the tree is CBT, and if the tree follows max-order property. Now, there are 2 ways to check if the tree is CBT.
//approach 1: Here, we first calc no. of nodes in the tree. Then we check for each index, whether the index of the node is >= no. of nodes in the tree.
//If this happens, we return false.
class Solution{
    private:
    int countnodes(struct Node* root){
        if(root == NULL) return 0;
        int ans = 1 + countnodes(root->left) + countnodes(root->right);
        return ans;
    }
    bool isCBT(struct Node* root, int numofnodes, int index){
        if(root == NULL) return true;
        if(index > numofnodes) return false;
        int left = (2*index), right = (2*index) + 1;
        return (isCBT(root->left, numofnodes, left) and isCBT(root->right, numofnodes, right));
    }
    bool MaxOrder(struct Node* root){
        if(root->left == NULL and root->right == NULL) return true;
        if(root->right == NULL and (root->data >= root->left->data)) return true;
        if(root->data >= root->left->data and root->data >= root->right->data) return (MaxOrder(root->left) and MaxOrder(root->right));
        return false;
    }
    public:
    bool isHeap(struct Node* tree){
        int numofnodes = countnodes(tree);
        if(isCBT(tree, numofnodes, 1) and MaxOrder(tree)) return true;
        return false;
    }
};

//approach 2: Here, we check whether the tree is CBT or not with the help of a queue. This is better approach.
//The idea is to do a level order traversal starting from the root. In the traversal, once a node is found which is Not a Full Node,
//all the following nodes must be leaf nodes. A node is ‘Full Node’ if both left and right children are not empty (or not NULL). 
class Solution{
    private:
    bool isCBT(struct Node* root){
        if(root == NULL) return true;
        queue<Node*> q;
        q.push(root);
        bool end = false; 
        while (!q.empty()){
            Node* current = q.front();
            q.pop();
            if(current->left == NULL and current->right != NULL) return false;
            if(current->left != NULL){
                if(end) return false;
                q.push(current->left);
            }
            if(current->right != NULL){
                if(end) return false;
                q.push(current->right);
            } 
            else end = true;
        }
        return true; 
    }
    bool MaxOrder(struct Node* root){
        if(root->left == NULL and root->right == NULL) return true;
        if(root->right == NULL and (root->data >= root->left->data)) return true;
        if(root->data >= root->left->data and root->data >= root->right->data) return (MaxOrder(root->left) and MaxOrder(root->right));
        return false;
    }
    public:
    bool isHeap(struct Node* tree){
        if(isCBT(tree) and MaxOrder(tree)) return true;
        return false;
    }
};

//Q3) Merge two binary Max heaps: https://www.geeksforgeeks.org/problems/merge-two-binary-max-heap0144/1 
//approach 1: Brute-Force: Push all elements of both vectors into a priority queue, and the push all elements from pq again into ans vector and return it.

//approach 2: add both the arrays and then call heapify function:
class Solution{
    private:
    void heapify(vector<int>& v, int n, int i){
        int largest = i, leftchild = (2*i) + 1, rightchild = (2*i) + 2;
        if(leftchild < n and v[leftchild] > v[largest]) largest = leftchild;
        if(rightchild < n and v[rightchild] > v[largest]) largest = rightchild;
        if(largest != i){
            swap(v[i], v[largest]);
            heapify(v, n, largest);
        }
    }
    public:
    vector<int> mergeHeaps(vector<int>& a, vector<int>& b, int n, int m){
        vector<int> c;
        for(auto i : a) c.push_back(i);
        for(auto i : b) c.push_back(i);
        int size = c.size();
        for(int i=(size/2)-1; i>=0; i--) heapify(c, size, i);
        return c;
    }
};

//Q4) Minimum Cost of ropes: https://www.geeksforgeeks.org/problems/minimum-cost-of-ropes-1587115620/1 
//approach 1: Brute-Force
//approach 2: Using min-heap.

//Q5) Convert BST to Min Heap: https://www.geeksforgeeks.org/convert-bst-min-heap/
//https://www.naukri.com/code360/problems/convert-bst-to-min-heap_920498
//Note: A Binary Heap is either Min Heap or Max Heap.
//approach 1:
void preorder(BinaryTreeNode* &root, vector<int>& v){
	if(root == NULL) return;
	preorder(root->left, v);
	v.push_back(root->data);
	preorder(root->right, v);
}
void inorder(BinaryTreeNode* &root, vector<int>& v, int& index){
	if(root == NULL) return;
	root->data = v[index];
	index += 1;
	inorder(root->left, v, index);
	inorder(root->right, v, index);
}
BinaryTreeNode* convertBST(BinaryTreeNode* root){
	vector<int> po;
	preorder(root, po);
	int index = 0;
	inorder(root, po, index);
	return root;
}

int main(){
    return 0;
}