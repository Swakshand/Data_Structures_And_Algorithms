#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//VVI Concept:
//Morris Traversal: https://www.geeksforgeeks.org/inorder-tree-traversal-without-recursion-and-without-stack/ 
//The above site implements Morris Traversal like inorder traversal. We can also make it like preorder or postorder traversal by modifying the position of print statement
//For Morris Traversal, TC: O(N) and SC: O(1).

//Q) Flatten binary tree to linked list: https://www.geeksforgeeks.org/problems/flatten-binary-tree-to-linked-list/1 
//approach 1: Brute Force: We made a vector<int> that stores the preorder traversal of the BT. Then we iterate the vector & make
//new nodes and assign the right ptr of prev node to the new node. But this approach is not inplace soln.
//TC: O(N), SC:O(N)
struct Node{
    int key;
    Node* left;
    Node* right;
};
class Solution{
    private:
    void print_preorder(Node* root, vector<int>& preorder){
        if(root == NULL) return;
        preorder.push_back(root->key);
        print_preorder(root->left, preorder);
        print_preorder(root->right, preorder);
    }
    public:
    void flatten(Node* root){
        vector<int> preorder;
        print_preorder(root, preorder);
        int size = preorder.size();
        Node* head;
        if(size == 1) return;
        if(size == 2){
            head = new Node();
            head->key = preorder[1];
            root->right = head;
            root->left = NULL;
            return;
        }
        head = new Node();
        head->key = preorder[1];
        Node* temp = head;
        for(int i=2; i<size; i++){
            Node* new_node = new Node();
            new_node->key = preorder[i];
            temp->right = new_node;
            temp->left = NULL;
            temp = new_node;
        }
        root->right = head;
        root->left = NULL;
    }
};

//approach 2: modification of approach 1(same TC and SC). this is also not an inplace solution
class Solution{
    private:
    void preorder(Node* root, Node* &temp){
        if(root == NULL) return;
        Node* new_node = new Node();
        new_node->key = root->key;
        temp->right = new_node;
        temp = new_node;
        preorder(root->left, temp);
        preorder(root->right, temp);
    }
    public:
    void flatten(Node *root){
        Node* left_subtree = root->left;
        Node* right_subtree = root->right;
        root->left = NULL;
        root->right = NULL;
        Node* temp = root;
        preorder(left_subtree, temp);
        preorder(right_subtree, temp);
    }
};

//approach 3: using Recursion(inplace solution): we can make a resursive fn that retuns the LL of desired class.
//First we make a call for root->left, and then root->right, then connect root to left LL, connect left LL to the right LL.

//approach 4 (Most optimal and inplace soln.): Using Morris traversal. We used Morris traversal, as the desired aux. SC is O(1) here.
void flatten(Node *root){
    Node* curr = root;
    while(curr != NULL){
        if(curr->left){
            Node* pred = curr->left;
            while(pred->right) pred = pred->right;
            pred->right = curr->right;
            curr->right = curr->left;
            curr->left = NULL;
        }
        curr= curr->right;
    }
}

int main(){
    return 0;
}