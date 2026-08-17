#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//BST is a DS in which every node in the left subtree of root node, has smaller value than root->data, & every node in the right subtree of root node has larger value than root->data
class Node{
    public:
    int data;
    Node* left;
    Node* right;

    Node(int d){
        this->data = d;
        this->left = NULL;
        this->right = NULL;
    }
};

//TC of insertion in BST is O(logN), as we follow similar approach as in Binary Search. Here, we either ignore the left part or right part at every step.
Node* insertintoBST(Node* root, int d){
    if(root == NULL){
        root = new Node(d);
        return root;
    }
    if(d > root->data) root->right = insertintoBST(root->right, d);
    else root->left = insertintoBST(root->left, d);
    return root;
}

void takeInput(Node* root){
    int data;
    cin>>data;
    while(data != -1){
        root = insertintoBST(root, data);
        cin>>data;
    }
}

void LevelOrderTraversal(Node* root){ //level-order traversal is also called breadth-first search(BFS)
    queue<Node*> q;
    q.push(root);
    q.push(NULL); //for the purpose of separation b/w 2 lines/rows of the tree
    while(!q.empty()){
        Node* temp=q.front();
        q.pop();
        //below is a separator function
        if(temp=NULL){ //purana level complete ho chuka hai
            cout<<endl;
            if(!q.empty()){ //means queue still has some child nodes
                q.push(NULL);
            }
        }
        else{
            cout<<temp->data<<" ";
            if(temp->left) q.push(temp->left);
            if(temp->right) q.push(temp->right);
        }
    }
}

//"INORDER OF A BST IS ALWAYS SORTED!"
void inorder(Node* root){
    if(root==NULL){ //base case
        return;
    }
    inorder(root->left);
    cout<<root->data<<" ";
    inorder(root->right);
}

//Q) Find element in BST: https://www.naukri.com/code360/problems/search-in-bst_1402878?leftPanelTabValue=SUBMISSION 
//average case TC: O(logN), worst case TC: O(N), SC :O(Height of tree)
bool searchInBST(Node* root, int x){
    if(root == NULL) return false;
    if(root->data == x) return true;
    bool l = false, r = false;
    if(x < root->data) l = searchInBST(root->left, x);
    else r = searchInBST(root->right, x);
    return (l or r);
}
//If we can write this code in iterative way, we can reduce SC to O(1).
bool searchInBST(Node* root, int x){
    Node* temp = root;
    while(temp != NULL){
        if(temp->data == x) return true;
        else if(x < temp->data) temp = temp->left;
        else temp = temp->right;
    }
    return false;
}

//fncs. to find min and max element in BST:
int min_value(Node* root){
    Node* temp = root;
    while(temp->left != NULL) temp = temp->left;
    return temp->data;
}
int max_value(Node* root){
    Node* temp = root;
    while(temp->right != NULL) temp = temp->right;
    return temp->data;
}

//TC of deletion: O(H) in avg case, & O(N) in worst case.
Node* deleteFromBST(Node* root, int val){
    //base case
    if(root == NULL) return root;
    if(root->data == val){
        //0 child
        if(root->left == NULL and root->right == NULL){
            delete root;
            return NULL;
        }
        //1 child (left child is present)
        if(root->left != NULL and root->right == NULL){
            Node* temp = root->left;
            delete root;
            return temp;
        }
        //1 child (right child is present)
        if(root->right != NULL and root->left == NULL){
            Node* temp = root->right;
            delete root;
            return temp;
        }
        //2 child
        if(root->left != NULL and root->right != NULL){
            int mini = min_value(root->right);
            root->data = mini;
            root->right = deleteFromBST(root->right, mini);
            return root;
            //here, we could have also used max element from left subtree. Both approaches are correct.
        }
    }
    else if(root->data > val){
        //left part me jao
        root->left = deleteFromBST(root->left, val);
        return root;
    }
    else{
        //right part me jao
        root->right = deleteFromBST(root->right, val);
        return root;
    }
}
//another approach for deletion: https://www.youtube.com/watch?v=kouxiP_H5WE 

//Read Inorder Successor and Inorder Predecesor of BST: https://www.youtube.com/watch?v=SXKAD2svfmI TC:O(H) and SC:O(1).
int main(){
    Node* root = NULL;
    cout<<"Enter data to be inserted into BST: "<<endl;
    takeInput(root);
    cout<<"Printing the BST:"<<endl;
    LevelOrderTraversal(root);
    inorder(root);
    return 0;
}