#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Implementation of a Binary Tree:
class node{
    public:
    int data;
    node* left;
    node* right;

    node(int d){
        this->data = d;
        this->left=NULL;
        this->right=NULL;
    }
};

node* buildTree(node* root){ //function for building a binary tree
    cout<<"Enter the data: "<<endl;
    int data;
    cin>>data;
    root = new node(data);    
    if(data == -1) return NULL;

    cout<<"Enter data for inserting in left of "<<data<<endl;
    root->left = buildTree(root->left);
    cout<<"Enter data for inserting in right of "<<data<<endl;
    root->right = buildTree(root->right);
    return root;
}

void LevelOrderTraversal(node* root){ //level-order traversal is also called breadth-first search(BFS)
    queue<node*> q;
    q.push(root);
    q.push(NULL); //for the purpose of separation b/w 2 lines/rows of the tree
    while(!q.empty()){
        node* temp=q.front();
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

void inorder(node* root){
    if(root==NULL){ //base case
        return;
    }
    inorder(root->left);
    cout<<root->data<<" ";
    inorder(root->right);
}
void preorder(node* root){
    if(root==NULL) { //base case
        return;
    }
    cout<<root->data<<" ";
    preorder(root->left);
    preorder(root->right);
}
void postorder(node* root){
    if(root==NULL){ //base case
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout<<root->data<<" ";
}

void buildFromLevelOrder(node* &root){
    queue<node*> q;
    cout<<"Enter data for root"<<endl;
    int data;
    cin>>data;
    root = new node(data);
    q.push(root);
    while(!q.empty()){
        node* temp=q.front();
        q.pop();
        cout<<"Enter left node data for: "<<temp->data<<endl;
        int leftData;
        cin>>leftData;
        if(leftData!=-1){
            temp->left = new node(leftData);
            q.push(temp->left);
        }
        cout<<"Enter right node data for: "<<temp->data<<endl;
        int rightData;
        cin>>rightData;
        if(rightData!=-1){
            temp -> right=new node(rightData);
            q.push(temp->right);
        }
    }
}

//https://www.codingninjas.com/studio/problems/count-leaf-nodes_893055?source=youtube&campaign=LoveBabbar_Codestudio&leftPanelTab=1
//count no. of leaf nodes in a tree
void inorder(node* root, int &ans){
    if(root==NULL){
        return;
    }
    inorder(root->left, ans);
    if(root->left==NULL and root->right==NULL) ans++;
    inorder(root->right, ans);
}
int noOfLeafNodes(node *root){
    int ans=0;
    inorder(root, ans);
    return ans;
}

int main(){
    //Tree is a type of non-linear data structure, where one node can be linked with sevaral other nodes.
    //Types: node, root, children, parent, siblings, ancestors, descendant, leaf.
    //A binary tree is a tree, in which every node can have less than equal to 2 children(ie, 0, 1, or 2 children).
    //If the nodes of a tree has multiple children, then it is called an n-ary tree. In this, pointers to child nodes are stored in a list<node*> list.
    node* root=NULL;

    //buildFromLevelOrder(root);
    //creating a tree:
    root=buildTree(root);
    //the tree we created: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1
    cout<<"Printing the level order tracersal output "<<endl;
    LevelOrderTraversal(root);

    //inorder: LNR (left node right)
    //preorder: NLR (node left right)
    //postorder: LRN (left right node)
    cout<<"inorder traversal is: ";
    inorder(root); 
    cout<<endl<<"preorder traversal is: ";
    preorder(root); 
    cout<<endl<<"postorder traversal is: ";
    postorder(root);
    return 0;
}