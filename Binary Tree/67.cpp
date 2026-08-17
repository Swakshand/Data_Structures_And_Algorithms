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

//Q) Time to burn the entire binary tree:
//https://www.geeksforgeeks.org/problems/burning-tree/1 
//approach 1: my approach(Brute Force): first we made unordered_map<Node*, Node*> to store the parent of every node.
//Then, we found the target node using find_target fn. We also made unordered_map<Node*, bool> to store whether a node has already
//been burned or not. Then we used the burn fn, which calls for left, right and parent nodes at every function call.
//TC:O(N), SC:O(N)
class Solution{
    private:
    void find_parent(Node* root, unordered_map<Node*, Node*>& m){
        if(root == NULL) return;
        if(root->left != NULL){
            m[root->left] = root;
            find_parent(root->left, m);
        }
        if(root->right != NULL){
            m[root->right] = root;
            find_parent(root->right, m);
        }
    }
    void find_target(Node* root, Node* &tgt, int target, bool& found){
        if(root == NULL) return;
        if(root->data == target){
            found = true;
            tgt = root;
            return;
        }
        if(!found) find_target(root->left, tgt, target, found);
        if(!found) find_target(root->right, tgt, target, found);
    }
    void burn(Node* root, int& min_time, int samay, unordered_map<Node*, bool>& is_burned, unordered_map<Node*, Node*>& m){
        if(root != NULL and !is_burned[root]){
            is_burned[root] = true;
            burn(root->left, min_time, samay+1, is_burned, m);
            burn(root->right, min_time, samay+1, is_burned, m);
            burn(m[root], min_time, samay+1, is_burned, m);
            min_time = max(samay, min_time);
        }
    }
    public:
    int minTime(Node* root, int target){
        int min_time = 0;
        unordered_map<Node*, Node*> m;
        find_parent(root, m);
        bool found = false;
        Node* tgt;
        find_target(root, tgt, target, found);
        unordered_map<Node*, bool> is_burned;
        burn(tgt, min_time, 0, is_burned, m);
        return min_time;
    }
}; //good job!

//more efficient version of above code. Clubbed the find_parent and find_target fns. //TC:O(N), SC:O(N)
class Solution{
    private:
    void find_parent(Node* root, unordered_map<Node*, Node*>& m, Node* &tgt, int target){
        if(root == NULL) return;
        if(root->data == target) tgt = root;
        if(root->left != NULL){
            m[root->left] = root;
            find_parent(root->left, m, tgt, target);
        }
        if(root->right != NULL){
            m[root->right] = root;
            find_parent(root->right, m, tgt, target);
        }
    }
    void burn(Node* root, int& min_time, int samay, unordered_map<Node*, bool>& is_burned, unordered_map<Node*, Node*>& m){
        if(root != NULL and !is_burned[root]){
            is_burned[root] = true;
            burn(root->left, min_time, samay+1, is_burned, m);
            burn(root->right, min_time, samay+1, is_burned, m);
            burn(m[root], min_time, samay+1, is_burned, m);
            min_time = max(samay, min_time);
        }
    }
    public:
    int minTime(Node* root, int target){
        int min_time = 0;
        unordered_map<Node*, Node*> m;
        Node* tgt;
        find_parent(root, m, tgt, target);
        unordered_map<Node*, bool> is_burned;
        burn(tgt, min_time, 0, is_burned, m);
        return min_time;
    }
};

//a bit more optimized version of previous codes. same TC and SC
class Solution{
    private:
    void find_parent(Node* root, unordered_map<Node*, Node*>& m, Node* &tgt, int target, bool& found){
        if(root->data == target){
            tgt = root;
            found = true;
            return;
        }
        if(!found and root->left != NULL){
            m[root->left] = root;
            find_parent(root->left, m, tgt, target, found);
        }
        if(!found and root->right != NULL){
            m[root->right] = root;
            find_parent(root->right, m, tgt, target, found);
        }
    }
    void burn(Node* root, int& min_time, int samay, unordered_map<Node*, bool>& is_burned, unordered_map<Node*, Node*>& m){
        if(root != NULL and !is_burned[root]){
            is_burned[root] = true;
            burn(root->left, min_time, samay+1, is_burned, m);
            burn(root->right, min_time, samay+1, is_burned, m);
            burn(m[root], min_time, samay+1, is_burned, m);
            min_time = max(samay, min_time);
        }
    }
    public:
    int minTime(Node* root, int target){
        int min_time = 0;
        unordered_map<Node*, Node*> m;
        Node* tgt;
        bool found = false;
        find_parent(root, m, tgt, target, found);
        unordered_map<Node*, bool> is_burned;
        burn(tgt, min_time, 0, is_burned, m);
        return min_time;
    }
};

//solution provided in video(but less optimal than mine):
//first we create a mapping that contains the parent of every node, using LOT, and also found the target node using the same fnc.
//Then, we burned the tree by 2 DSs, map and a queue. The nodes that are freshly burned are inserted into queue, and everytime a new node
//is inserted into queue, we do time++.
class Solution{
    public:
    // create mapping
    // return target node
    Node* createParentMapping(Node* root, int target, map<Node*, Node*> &nodeToParent){
        Node* res = NULL;
        queue<Node*> q;
        q.push(root);
        nodeToParent[root] = NULL;
        while(!q.empty()){
            Node* front = q. front();
            q.pop();
            if(front->data == target) res = front;
            if(front->left){
                nodeToParent[front->left] = front;
                q.push(front->left);
            }
            if(front->right){
                nodeToParent[front->right] = front;
                q.push(front->right);
            }
        }
        return res;
    }
    int burnTree(Node* root, map<Node*, Node*> &nodeToParent){
        map<Node*, bool> visited;
        queue<Node*> q;
        q.push(root);
        visited[root] = true;
        int ans = 0;
        while(!q.empty()){
            bool flag = 0;
            int size = q.size();
            for(int i=0; i<size; i++){
                // process neighbouriong nodes
                Node* front = q.front();
                q.pop();
                if(front->left && !visited[front->left]){
                    flag = 1;
                    q.push(front->left);
                    visited [front->left] = 1;
                }
                if(front->right && !visited[front->right]){
                    flag = 1;
                    q.push(front->right);
                    visited[front->right] == 1;
                }
                if(nodeToParent[front] && !visited[nodeToParent[front]]){
                    flag = 1;
                    q.push(nodeToParent[front]);
                    visited[nodeToParent [front]] = 1;
                }
                if(flag == 1) ans++;
            }
        }
        return ans;
    }
    int minTime(Node* root, int target){
        // algo:
        // step 1: create nodeToParent mapping
        // step 2: find target node
        // step 3: burn the tree in min time
        map<Node*, Node*> nodeToParent;
        Node* targetNode = createParentMapping(root, target, nodeToParent);
        int ans = burnTree(targetNode, nodeToParent);
        return ans;
    }
}; //TC: O(N), if we use unordered_map, else O(NlogN), SC: O(N).

//MUST MUST EXPLORE OTHER APPROACHES FROM THE EDITORIAL: https://www.geeksforgeeks.org/problems/burning-tree/1 
int main(){
    return 0;
}