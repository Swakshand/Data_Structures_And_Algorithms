#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
struct Node{
    int data;
    Node *left;
    Node *right;

    Node(int val){
        data = val;
        left = right = NULL;
    }
};

//*********************ALL Qs OF THIS VIDEO ARE V.V. IMP AND TOUGH, I REPEAT, ALL***********************
//https://practice.geeksforgeeks.org/problems/zigzag-tree-traversal/1
//Zig-Zag tree traversal:
class Solution{
    private:
    void LevelOrderTraversal(Node* root, vector<vector<int>> &ans){ //level-order traversal is also called breadth-first search(BFS)
        queue<Node*> q;
        vector<int> v;
        q.push(root);
        q.push(NULL); //for the purpose of separation b/w 2 lines/rows of the tree
        while(!q.empty()){
            Node* temp=q.front();
            q.pop();
            //below is a separator function
            if(temp=NULL){ //purana level complete ho chuka hai
                ans.push_back(v);
                v.clear();
                if(!q.empty()){ //means queue still has some child nodes
                    q.push(NULL);
                }
            }
            else{
                v.push_back(temp->data);
                if(temp->left != NULL){
                    q.push(temp->left);
                }
                if(temp->right != NULL){
                    q.push(temp->right);
                }
            }
        }
    }
    public:
    vector<int> zigZagTraversal(Node* root){
        vector<int> ans;
        vector<vector<int>> v;
        LevelOrderTraversal(root, v);
        for(int i=1; i<v.size(); i+=2){
            reverse(v[i].begin(), v[i].end());
        }
        for(int i=0; i<v.size(); i++){
            for(int j=0; j<v[i].size(); j++){
                ans.push_back(v[i][j]);
            }
        }
        return ans;
    }
}; //brute-force codewritten by me, but dont know why it gave segmentation fault!

//another Brute force code written by me, and gave Seg Fault on one TC: 9 6 N N N: first we write the level order traversal of the tree,
//the final LOT will be stored in ref named queue. then we initialize a variable lefttoright as true, and start traversing the ref queue.
//when we encounter a NULL node, we change lefttoright = !lefttoright. When lefttoright is true, we simply push the node at ref front into ans vector.
//When lefttoright is false, we we use a stack to reverse the nodes at that level in LOT traversal.
class Solution{
    public:
    vector<int> zigZagTraversal(Node* root){
        vector<int> ans;
        queue<Node*> q;
        queue<Node*> ref;
        q.push(root);
        q.push(NULL);
        while(!q.empty()){
            Node* temp = q.front();
            ref.push(temp);
            q.pop();
            if(q.empty()) break;
            if(temp == NULL) q.push(NULL);
            else{
                if(temp->left != NULL) q.push(temp->left);
                if(temp->right != NULL) q.push(temp->right);
            }
        }
        bool lefttoright = true;
        stack<Node*> s;
        while(!ref.empty()){
            if(ref.front() == NULL){
                lefttoright = !lefttoright;
                ref.pop();
            }
            if(lefttoright){
                ans.push_back(!ref.empty() and ref.front()->data);
                ref.pop();
            }
            else{
                while(!ref.empty() and ref.front() != NULL){
                    s.push(ref.front());
                    ref.pop();
                }
                while(!s.empty()){
                    ans.push_back(s.top()->data);
                    s.pop();
                }
            }
        }
        return ans;
    }
};

class Solution{
    public:
    vector<int> zigZagTraversal(Node* root){
    	vector<int> result;
    	if(root==NULL) return result;
    	queue<Node*> q;
    	q.push(root);
    	bool leftToRight=true;

    	while(!q.empty()){	    
    	    int size=q.size();
    	    vector<int> ans(size);
    	    for(int i=0; i<size; i++){ //process at every level
    	        Node* frontNode=q.front();
    	        q.pop();
    	        //normal insert or reverse insert 
    	        int index;
                if(leftToRight) index=i;
                else index=size-i-1;
    	        ans[index]=frontNode->data;
    	        if(frontNode->left) q.push(frontNode -> left);
    	        if(frontNode->right) q.push(frontNode -> right);
    	    }
    	    leftToRight = !leftToRight; //direction change karni h
    	    for(auto i: ans) result.push_back(i);
    	}
    	return result;
    }
}; //solution provided in the video: TC: O(N) and worst case SC: O(N)

//***************************good question*************************
//https://practice.geeksforgeeks.org/problems/boundary-traversal-of-binary-tree/1
class Solution{
    private:
    void left_traversal(Node* root, vector<int>& ans){
        if(root->left==NULL and root->right==NULL) return;
        ans.push_back(root->data);
        if(root->left != NULL) left_traversal(root->left, ans);
        else left_traversal(root->right, ans);
    }
    void leaf_traversal(Node* root, vector<int>& ans){
        if(root == NULL) return;
        leaf_traversal(root->left, ans);
        if(root->left==NULL and root->right==NULL) ans.push_back(root->data);
        leaf_traversal(root->right, ans);
    }
    void right_traversal(Node* root, vector<int>& ans){
        if(root->left==NULL and root->right==NULL) return;
        ans.push_back(root->data);
        if(root->right != NULL) right_traversal(root->right, ans);
        else right_traversal(root->left, ans);
    }
    public:
    vector<int> boundary(Node* root){
        vector<int> ans;
        ans.push_back(root->data);
        if(root->left==NULL and root->right==NULL) return ans;
        if(root->left != NULL) left_traversal(root->left, ans);
        leaf_traversal(root, ans);
        vector<int> store;
        if(root->right != NULL) right_traversal(root->right, store);
        reverse(store.begin(), store.end());
        for(auto i : store) ans.push_back(i);
        return ans;
    }
}; //code written by me, and accepted on GFG

class Solution {
public:
    void traverseLeft(Node* root, vector<int> &ans){
        if((root==NULL) || (root->left==NULL && root->right==NULL)) return;  
        ans.push_back(root->data);
        if(root->left) traverseLeft(root->left, ans);
        else traverseLeft(root->right, ans); 
    }
    void traverseLeaf(Node* root, vector<int> &ans){
        if(root==NULL) return ;
        if(root->left==NULL && root->right==NULL){
            ans.push_back(root->data);
            return;
        }
        traverseLeaf(root->left, ans);
        traverseLeaf(root->right, ans);
    }
    void traverseRight(Node* root, vector<int> &ans){
        if((root==NULL) || (root->left==NULL && root->right==NULL)) return ;
        if(root->right) traverseRight(root->right, ans);
        else traverseRight(root->left, ans);
        ans.push_back(root->data); //wapas aagye, aur wapas aate hue print krwaya
    }
    
    vector <int> boundary(Node *root){
        vector<int> ans;
        if(root==NULL) return ans;
        ans.push_back(root->data);
        traverseLeft(root->left, ans); //store left part
        //traverse Leaf Nodes
        traverseLeaf(root->left, ans); //left subtree
        traverseLeaf(root->right, ans); //right subtree
        traverseRight(root->right, ans); //traverse right part
        return ans;
    }
}; //solution that was provided in video, best logic!

//https://practice.geeksforgeeks.org/problems/print-a-binary-tree-in-vertical-order/1
//Vertical traversal of a binary-tree
class Solution{
    private:
    void inorder(Node* root, int num, map<int, vector<int>> &m){
        if(root==NULL){
            return;
        }
        m[num].push_back(root->data);
        inorder(root->left, num-1, m);
        inorder(root->right, num+1, m);
    }
    public:
    vector<int> verticalOrder(Node *root){
        vector<int> ans;
        map<int, vector<int>> m;
        inorder(root, 0, m);
        map<int, vector<int>> :: iterator it;
        for(it=m.begin(); it!=m.end(); it++){
            for(int i=0; i<(it->second).size(); i++){
                ans.push_back((it->second)[i]);
            }
        }
        return ans;
    }
}; //code written by me, but not all testcases were passed, dont know why!

class Solution{
    public:
    vector<int> verticalOrder(Node* root){
        vector<int> ans;
        map<int, vector<int>> m;
        queue<pair<Node*, int>> q;
        q.push(make_pair(root, 0));
        while(!q.empty()){
            pair<Node*, int> p = q.front();
            q.pop();
            Node* frontnode = p.first;
            int h_level = p.second;
            m[h_level].push_back(frontnode->data);
            if(frontnode->left != NULL) q.push(make_pair(frontnode->left, h_level - 1));
            if(frontnode->right != NULL) q.push(make_pair(frontnode->right, h_level + 1));
        }
        for(auto i : m){
            vector<int> v = i.second;
            for(auto j : v) ans.push_back(j);
        }
        return ans;
    }
}; //code written by me on TC: O(N*logN), SC: O(N). Based on LOT of BT, & we also stored the horizontal level of every node.

class Solution{
    public:
    vector<int> verticalOrder(Node *root){
        map<int, map<int, vector<int>>> nodes;
        queue<pair<Node*, pair<int, int>>> q;
        vector<int> ans;
        if(root==NULL) return ans; 
        q.push(make_pair(root, make_pair(0,0)));
        
        while(!q.empty()){
            pair<Node*, pair<int, int>> temp=q.front();
            q.pop();
            Node* frontNode = temp.first;
            int hd = temp.second.first;
            int lvl = temp.second.second;
            nodes[hd][lvl].push_back(frontNode->data);
            if(frontNode->left) q.push(make_pair(frontNode->left, make_pair(hd-1, lvl+1) ));
            if(frontNode->right) q.push(make_pair(frontNode->right, make_pair(hd+1, lvl+1)));
        }
        for(auto i: nodes){
            for(auto j:i.second){
                for(auto k:j.second) ans.push_back(k);
            }
        }
        return ans;
    }
}; //solution provided in video, exactly similar to code written by me.

//https://practice.geeksforgeeks.org/problems/top-view-of-binary-tree/1
//Top view of a binary tree:
//approach 1: recursion: first go left, then go right
class Solution{
    private:
    void goleft(Node* root, vector<int> &leftpart, vector<int> &rightpart, int index){
        if(index<0 and abs(index)==rightpart.size()) rightpart.push_back(root->data);
        if(index>=0 and leftpart.size()==index) leftpart.push_back(root->data);
        if(root->left==NULL and root->right==NULL){
            return;
        }
        //if(index>=0 and leftpart.size()==index) leftpart.push_back(root->data);
        if(root->left!=NULL) goleft(root->left, leftpart, rightpart, index+1);
        if(root->right!=NULL) goleft(root->right, leftpart, rightpart, index-1);
    }
    void goright(Node* root, vector<int> &rightpart, vector<int> &leftpart, int index){
        if(index<0 and abs(index)==leftpart.size()) leftpart.push_back(root->data);
        if(index>=0 and rightpart.size()==index) rightpart.push_back(root->data);
        if(root->left==NULL and root->right==NULL){
            return;
        }
        //if(index>=0 and rightpart.size()==index) rightpart.push_back(root->data);
        if(root->right!=NULL) goright(root->right, rightpart, leftpart, index+1);
        if(root->left!=NULL) goright(root->left, rightpart, leftpart, index-1);
    }
    public:
    vector<int> topView(Node *root){
        vector<int> ans;
        vector<int> leftpart;
        vector<int> rightpart;
        goleft(root, leftpart, rightpart, 0);
        goright(root, rightpart, leftpart, 0);
        for(int i=leftpart.size()-1; i>=1; i--) ans.push_back(leftpart[i]);
        for(int i=0; i<rightpart.size(); i++) ans.push_back(rightpart[i]);
        return ans;
    }
}; //logically correct code written by me, but only half of the testcases were passed

class Solution{
    private:
    void goleft(Node* root, vector<int>& ans, int index){
        if(root == NULL) return;
        if(index == ans.size()) ans.push_back(root->data);
        goleft(root->left, ans, index+1);
        goleft(root->right, ans, index-1);
    }
    void goright(Node* root, vector<int>& ans, int index, int size){
        if(root == NULL) return;
        if(index == (ans.size() - size)) ans.push_back(root->data);
        goright(root->right, ans, index+1, size);
        goright(root->left, ans, index-1, size);
    }
    public:
    vector<int> topView(Node *root){
        vector<int> ans;
        goleft(root, ans, 0);
        reverse(ans.begin(), ans.end());
        ans.pop_back();
        goright(root, ans, 0, ans.size());
        return ans;
    }
}; //same approach with better code, but only a few TCs were not passed, but logically 100% correct.

//approach 2: using LOT and map<int, int>: self understanding code:
//optimal approach written by me:
class Solution{
    public:
    vector<int> topView(Node *root){
        vector<int> ans;
        queue<pair<Node*, int>> q;
        map<int, int> m;
        q.push(make_pair(root, 0));
        while(!q.empty()){
            pair<Node*, int> p = q.front();
            q.pop();
            Node* node = p.first;
            int index = p.second;
            if(m[index] == 0) m[index] = node->data;
            if(node->left != NULL) q.push(make_pair(node->left, index-1));
            if(node->right != NULL) q.push(make_pair(node->right, index+1));
        }
        for(auto i : m) ans.push_back(i.second);
        return ans;
    }
};

//one more correct solution is possible: if we replace line 247 of vertical traversal by if((m[hordist]).size()==0) m[hordist].push_back(num); rest all things same of that code

//https://practice.geeksforgeeks.org/problems/bottom-view-of-binary-tree/1
//approach 1: just remove if statement from prev code. very intuitive
class Solution{
    public:
    vector<int> bottomView(Node *root){
        vector<int> ans;
        queue<pair<Node*, int>> q;
        map<int, int> m;
        q.push(make_pair(root, 0));
        while(!q.empty()){
            pair<Node*, int> p = q.front();
            q.pop();
            Node* node = p.first;
            int index = p.second;
            m[index] = node->data;
            if(node->left != NULL) q.push(make_pair(node->left, index-1));
            if(node->right != NULL) q.push(make_pair(node->right, index+1));
        }
        for(auto i : m) ans.push_back(i.second);
        return ans;
    }
}; //brilliant job done!!!

//https://practice.geeksforgeeks.org/problems/left-view-of-binary-tree/1
//approach 1:
//left-view of a binary tree:
vector<int> leftView(Node *root){
    vector<int> ans;
    if(root==NULL) return ans;
    map<int, int> m;
    queue<pair<Node*, int>> q;
    q.push(make_pair(root, 0));
    m[0]=root->data;
    if(root->left != NULL) q.push(make_pair(root->left, 1));
    if(root->right != NULL) q.push(make_pair(root->right, 1));
    while(q.size() > 1){
        pair<Node*, int> temp=q.front();
        q.pop();
        Node* frontnode=temp.first;
        if(frontnode==root){
            q.push(make_pair(root, 0));
            pair<Node*, int> t=q.front();
            Node* fn=t.first;
            int vertdist=t.second;
            m[vertdist]=(fn->data);
        }
        else{
            int vd=temp.second;
            if(frontnode->left != NULL) q.push(make_pair(frontnode->left, vd+1));
            if(frontnode->right != NULL) q.push(make_pair(frontnode->right, vd+1));
        }
    }
    for(auto i:m) ans.push_back(i.second);
    return ans;
} //again, brilliant job done!!! Did this by level order traversal, below is the code of same Q, by recursive traversal

//another code of LOT for right view:
class Solution{
    public:
    vector<int> rightView(Node *root){
        vector<int> ans;
        queue<pair<Node*, int>> q;
        map<int, int> m;
        q.push(make_pair(root, 1));
        int previndex = 0;
        while(!q.empty()){
            pair<Node*, int> p = q.front();
            q.pop();
            Node* node = p.first;
            int index = p.second;
            if(index > previndex) m[index] = node->data;
            previndex = index;
            if(node->right != NULL) q.push(make_pair(node->right, index+1));
            if(node->left != NULL) q.push(make_pair(node->left, index+1));
        }
        for(auto i : m) ans.push_back(i.second);
        return ans;
    }
};

//another code of LOT for left view:
vector<int> leftView(Node* root){
    vector<int> ans;
    if(root == NULL) return ans;
    queue<pair<Node*, int>> q;
    map<int, int> m;
    q.push(make_pair(root, 1));
    int previndex = 0;
    while(!q.empty()){
        pair<Node*, int> p = q.front();
        q.pop();
        Node* node = p.first;
        int index = p.second;
        if(index > previndex) m[index] = node->data;
        previndex = index;
        if(node->left != NULL) q.push(make_pair(node->left, index+1));
        if(node->right != NULL) q.push(make_pair(node->right, index+1));
    }
    for(auto i : m) ans.push_back(i.second);
    return ans;
}

void solve(Node* root, vector<int> &ans, int level){
    if(root == NULL) return;
    if(level == ans.size()) ans.push_back(root->data);
    solve(root->left, ans, level+1);
    solve(root->right, ans, level+1);
}
vector<int> leftView(Node *root){
    vector<int> ans;
    solve(root, ans, 0);
    return ans;
} //the simplest possible code using recursion.

//Similarly, for right view:
void solve(Node* root, vector<int> &ans, int level){
    if(root==NULL) return;
    if(level==ans.size()) ans.push_back(root->data);
    solve(root->right, ans, level+1);
    solve(root->left, ans, level+1);
}
vector<int> leftView(Node *root){
    vector<int> ans;
    solve(root, ans, 0);
    return ans;
}

//https://practice.geeksforgeeks.org/problems/diagonal-traversal-of-binary-tree/1
//Diagonal traversal of a binary tree
void inorder(Node* root, map<int, vector<int>> &m, int index){
    if(root==NULL) return;
    inorder(root->left, m, index+1);
    m[index].push_back(root->data);
    inorder(root->right, m, index);
}
vector<int> diagonal(Node* root){
    vector<int> ans;
    map<int, vector<int>> m;
    inorder(root, m, 0);
    for(auto i:m){
        for(int j=0; j<(i.second).size(); j++) ans.push_back((i.second)[j]);
    }
    return ans;
} //very very easy

//using LOT traversal and map:
vector<int> diagonal(Node *root){
    vector<int> ans;
    queue<pair<Node*, int>> q;
    map<int, vector<int>> m;
    q.push(make_pair(root, 0));
    while(!q.empty()){
        pair<Node*, int> p = q.front();
        q.pop();
        Node* frontnode = p.first;
        int index = p.second;
        m[index].push_back(frontnode->data);
        if(frontnode->left != NULL) q.push(make_pair(frontnode->left, index+1));
        if(frontnode->right != NULL) q.push(make_pair(frontnode->right, index));
    }
    for(auto i : m){
        vector<int> v = i.second;
        for(auto j : v) ans.push_back(j);
    }
    return ans;
} //absolutely correct code, but this was not asked in question, but absolutely correct code for what I thought.

int main(){
    return 0;
}