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

//https://practice.geeksforgeeks.org/problems/sum-of-the-longest-bloodline-of-a-tree/1
//Sum of nodes on the longest path from root to leaf node
//approach 1: first approach that came to my mind: we use map<int, int>, where the first no. denotes the size of the path, and second
//no. denotes the sum of that path. So, we push into the map on encountering every leaf node, and then return last element of map, as everything is stored in ascending order.
//TC: O(NlogN), SC: O(N)
class Solution{
    private:
    void solve(Node* root, map<int, int>& m, int index, int sum){
        sum += root->data;
        if(root->left == NULL and root->right == NULL){
            if(m[index] != 0) m[index] = max(m[index], sum);
            else m[index] = sum;
            return;
        }
        if(root->left != NULL) solve(root->left, m, index+1, sum);
        if(root->right != NULL) solve(root->right, m, index+1, sum);
    }
    public:
    int sumOfLongRootToLeafPath(Node *root){
        map<int, int> m;
        solve(root, m, 1, 0);
        int ans = 0;
        for(auto i : m) ans = i.second;
        return ans;
    }
};

//approach 2: another approach using map<int, int>
class Solution{
    private:
    void solve(Node* root, int size, map<int, int>& m, int sum, int& maxsize){
        sum += root->data;
        maxsize = max(maxsize, size);
        m[size] = max(m[size], sum);
        if(root->left == NULL and root->right == NULL) return;
        if(root->left != NULL) solve(root->left, size+1, m, sum, maxsize);
        if(root->right != NULL) solve(root->right, size+1, m, sum, maxsize);
    }
    public:
    int sumOfLongRootToLeafPath(Node *root){
        int maxsize = INT_MIN;
        map<int, int> m;
        solve(root, 1, m, 0, maxsize);
        return m[maxsize];
    }
};

//approach 3:
class Solution{
    private:
    void solve(Node* root, int& maxlevel, int level, int& ans, int sum){
        if(root == NULL) return;
        sum += root->data;
        if(level >= maxlevel){maxlevel = level; ans = max(ans, sum);}
        solve(root->left, maxlevel, level + 1, ans, sum);
        solve(root->right, maxlevel, level + 1, ans, sum);
    }
    public:
    int sumOfLongRootToLeafPath(Node *root){
        int maxlevel = 0, ans = 0;
        solve(root, maxlevel, 1, ans, 0);
        return ans;
    }
}; //Brilliant job!!!

//https://practice.geeksforgeeks.org/problems/lowest-common-ancestor-in-a-binary-tree/1
//Lowest common ancestor in a binary tree(always assume that both n1 and n2 are present in the tree)
//approach 1: brute force: store the path of n1 and n2 in a vector, then see first common element from the last.
class Solution{
    private:
    void fill_path_n1(Node* root, int n1, vector<Node*>& v, bool& found_n1){
        if(root == NULL) return;
        if(root->data == n1){
            v.push_back(root);
            found_n1 = true;
            return;
        }
        if(!found_n1) v.push_back(root);
        if(!found_n1) fill_path_n1(root->left, n1, v, found_n1);
        if(!found_n1) fill_path_n1(root->right, n1, v, found_n1);
        if(!found_n1) v.pop_back();
    }
    void fill_path_n2(Node* root, int n2, vector<Node*>& v, bool& found_n2){
        if(root == NULL) return;
        if(root->data == n2){
            v.push_back(root);
            found_n2 = true;
            return;
        }
        if(!found_n2) v.push_back(root);
        if(!found_n2) fill_path_n2(root->left, n2, v, found_n2);
        if(!found_n2) fill_path_n2(root->right, n2, v, found_n2);
        if(!found_n2) v.pop_back();
    }
    public:
    Node* lca(Node* root ,int n1 ,int n2 ){
        bool found_n1 = false, found_n2 = false;
        vector<Node*> path_n1;
        fill_path_n1(root, n1, path_n1, found_n1);
        vector<Node*> path_n2;
        fill_path_n2(root, n2, path_n2, found_n2);
        unordered_map<Node*, bool> m;
        for(auto i : path_n1) m[i] = true;
        int size = path_n2.size();
        for(int i=size-1; i>=0; i--){
            if(m[path_n2[i]]) return path_n2[i];
        }
        return NULL;
    }
};

//approach 2: using recursion:
class Solution{
    private:
    Node* solve(Node* root, int n1, int n2, Node* &ans){
        if(root == NULL) return NULL;
        Node* lefty = solve(root->left, n1, n2, ans);
        Node* righty = solve(root->right, n1, n2, ans);
        if(lefty != NULL and righty != NULL){
            ans = root;
            return lefty;
        }
        if(lefty != NULL){
            if(root->data == n1 or root->data == n2) ans = root;
            return lefty;
        }
        if(righty != NULL){
            if(root->data == n1 or root->data == n2) ans = root;
            return righty;
        }
        if(lefty==NULL and (root->data==n1 or root->data==n2)) return root;
        if(righty==NULL and (root->data==n1 or root->data==n2)) return root;
        return NULL;
    }
    public:
    Node* lca(Node* root, int n1, int n2){
        Node* ans;
        Node* does_not_matter = solve(root, n1, n2, ans);
        return ans;
    }
};

//another code of approach 2: as explained in video
class Solution{
    private:
    bool found(Node* root, int n){
        if(root==NULL) return false;
        if(root->data==n) return true;
        bool ans1=found(root->left, n);
        bool ans2=found(root->right, n);
        if(ans1 || ans2) return true;
        return false;
    }
    public:
    Node* lca(Node* root ,int n1 ,int n2){
        if(root->data==n1 or root->data==n2) return root;
        else if(found(root->left, n1) and found(root->right, n2)) return root;
        else if(found(root->left, n2) and found(root->right, n1)) return root;
        else if(found(root->left, n1) and found(root->left, n2)){
            Node* ans=lca(root->left, n1, n2);
            return ans;
        }
        else{
            Node* ans=lca(root->right, n1, n2);
            return ans;
        }
    }
};

class Solution{
    public:
    Node* lca(Node* root, int n1, int n2){
        if(root == NULL) return NULL;
        if(root->data==n1 or root->data==n2) return root;
        Node* leftans = lca(root->left, n1, n2);
        Node* rightans = lca(root->right, n1, n2);
        if(leftans != NULL and rightans != NULL) return root;
        else if(leftans != NULL and rightans == NULL) return leftans;
        else if(leftans == NULL and rightans != NULL) return rightans;
        else return NULL;
    }
}; //actual code provided in the video

//https://practice.geeksforgeeks.org/problems/k-sum-paths/1 K-sum paths in a BT:
//detailed solution here: https://www.techiedelight.com/count-paths-with-given-sum-binary-tree/
class Solution{
    private:
    void func(Node* root, int k, int &ans){
        if(root==NULL) return;
        k=k-(root->data);
        if(k==0) ans++;
        func(root->left, k, ans);
        func(root->right, k, ans);
    }
    public:
    int sumK(Node* root, int k){
        if(root==NULL) return 0;
        int ans1=sumK(root->left, k);
        int ans2=sumK(root->right, k);
        int ans3=0;
        func(root, k, ans3);
        return (ans1+ans2+ans3);
    }
}; //code written by me, logically absolutely correct, but gave TLE

class Solution{
  public:
    void solve(Node* root, int k, int &count, vector<int> path){
        if(root==NULL) return ;
        path.push_back(root->data);
        solve(root->left, k, count, path);
        solve(root->right, k, count, path);
        int sum=0;
        for(int i = path.size()-1; i>=0; i--){
            sum += path[i];
            if(sum == k) count++;
        }
        path.pop_back();
    }
    int sumK(Node *root,int k){
        vector<int> path;
        int count=0;
        solve(root, k, count, path);
        return count;
    }
}; //absolutely correct solution, but gave TLE

class Solution{
    private:
    void solve(Node* root, int k, vector<int>& path, int& ans){
        if(root == NULL) return;
        path.push_back(root->data);
        int sum = 0, size = path.size();
        for(int i=size-1; i>=0; i--){
            sum += path[i];
            if(sum == k) ans++;
        }
        solve(root->left, k, path, ans);
        solve(root->right, k, path, ans);
        path.pop_back();
    }
    public:
    int sumK(Node* root, int k){
        int ans = 0;
        vector<int> path;
        solve(root, k, path, ans);
        return ans;
    }
}; //TC:O(N^2) and SC:O(height of tree), but passed all testcases.

class Solution{
    public:
    void sumK_util(Node* root, int sum, int cur, int &ans, unordered_map<int, int> &mp){
        if(!root) return;
        //Adding the count of paths with current sum difference in the answer
        ans += mp[cur + root->data - sum];
        //Checking if the current sum is equal to the desired sum, then incrementing answer
        if(cur + root->data == sum) ans++;
        //Updating the count of paths with current sum difference
        mp[cur + root->data]++;
        //Recursive calls for left and right subtree
        sumK_util(root->left, sum, cur+root->data, ans, mp);
        sumK_util(root->right, sum, cur+root->data, ans, mp);
        //Backtracking step, decrementing the count of paths with current sum difference
        mp[cur+root->data]--;
    }
    int sumK(Node* root, int k){
        int ans = 0;
        unordered_map<int, int> mp;
        sumK_util(root, k, 0, ans, mp);
        return ans;
    }
}; //provided solution in O(N)

class Solution{
    private:
    void solve(Node* root, int k, int cumsum, unordered_map<int, int>& m, int& ans){
        if(root == NULL) return;
        cumsum += root->data;
        ans += m[cumsum - k];
        m[cumsum]++;
        if(cumsum == k) ans++;
        solve(root->left, k, cumsum, m, ans);
        solve(root->right, k, cumsum, m, ans);
        m[cumsum]--;
    }
    public:
    int sumK(Node* root, int k){
        int ans = 0;
        unordered_map<int, int> m;
        solve(root, k, 0, m, ans);
        return ans;
    }
}; //similar code written by me. Please understand it very very deeply!!!!!! Very Imp. Concept!!!!!!

//*****************************V. V. TOUGH*****************************
//https://practice.geeksforgeeks.org/problems/kth-ancestor-in-a-tree/1
//Kth ancestor in a tree
void inorder(Node* root, int &ans, int &check, int node, int k, bool &found){
    if(root==NULL) return;
    inorder(root->left, ans, check, node, k, found);
    if(check==0) ans=root->data;
    if(found==true){
        check--;
        return;
    }
    if(root->data == node){
        found=true;
        check--;
        return;
    }
    inorder(root->right, ans, check, node, k, found);
    if(check==0) ans=root->data;
    if(found==true){
        check--;
        return;
    }
    if(root->data == node){
        found=true;
        check--;
        return;
    }
}
int kthAncestor(Node* root, int k, int node){
    int ans=-1;
    int check=k;
    bool found=false;
    inorder(root, ans, check, node, k, found);
    return ans;
} //more simpler code written by me

Node* solve(Node* root, int &k, int node) {
    if(root==NULL) return NULL; //base case
    if(root->data==node) return root;
    Node* leftAns = solve(root->left, k, node);
    Node* rightAns = solve(root->right, k, node);
    if(leftAns!=NULL && rightAns==NULL){
        k--;
        if(k<=0){
            k = INT_MAX; //to lock the ans
            return root;
        }
        return leftAns;
    }
    if(leftAns == NULL && rightAns != NULL) {
        k--;
        if(k<=0){
            k = INT_MAX; //to lock the ans
            return root;
        }
        return rightAns;
    }
    return NULL;
}
int kthAncestor(Node* root, int k, int node){
    Node* ans = solve(root, k, node);
    if(ans == NULL || ans->data == node) return -1;
    else return ans->data;
} //code that was provided in the solution


void solve(Node* root, int k, int node, int& ans, int& count, bool& found){
    if(root == NULL) return;
    if(root->data == node){
        found = true;
        count++;
        return;
    }
    if(!found) solve(root->left, k, node, ans, count, found);
    if(!found) solve(root->right, k, node, ans, count, found);
    if(found){
        if(count == k) ans = root->data;
        count++;
        return;
    }
}
int kthAncestor(Node* root, int k, int node){
    int ans = -1, count = 0;
    bool found = false;
    solve(root, k, node, ans, count, found);
    return ans;
} //best and most most optimal code written by me.

//another approach could be to store the path in a vector, and when we encounter with required node, we pop the vector k times to get the ans., &
//if the vector becomes empty, we return -1.

//***************************TOUGH***************************
//https://practice.geeksforgeeks.org/problems/maximum-sum-of-non-adjacent-nodes/1
//Maximum sum of Non-adjacent nodes
class Solution{
    private:
    pair<int, bool> solve(Node* root){
        pair<int, bool> ans;
        if(root==NULL){
            ans=make_pair(0, false);
            return ans;
        }
        pair<int, bool> left=solve(root->left);
        pair<int, bool> right=solve(root->right);
        if(left.second==false && right.second==false){
            ans=make_pair(left.first + right.first + root->data, true);
            return ans;
        }
        else if(left.second==true && right.second==false){
            if(root->data > root->left->data){
                int extra=root->data - root->left->data;
                ans=make_pair(left.first + right.first + extra, true);
                return ans;
            }
            else{
                ans=make_pair(left.first + right.first, false);
                return ans;
            }
        }
        else if(left.second==false && right.second==true){
            if(root->data > root->right->data){
                int extra=root->data - root->right->data;
                ans=make_pair(left.first + right.first + extra, true);
                return ans;
            }
            else{
                ans=make_pair(left.first + right.first, false);
                return ans;
            }
        }
        else{
            if(root->data > (root->left->data + root->right->data)){
                int extra=root->data - (root->left->data + root->right->data);
                ans=make_pair(left.first + right.first + extra, true);
                return ans;
            }
            else{
                ans=make_pair(left.first + right.first, false);
                return ans;
            }
        }
    }
    public:
    int getMaxSum(Node *root){
        pair<int, bool> ans=solve(root);
        return ans.first;
    }
}; //code written by me, but not logically correct

class Solution{
    private:
    pair<int, int> solve(Node* root){
        pair<int, int> ans;
        if(root==NULL){
            ans=make_pair(0, 0);
            return ans;
        }
        pair<int, int> left=solve(root->left);
        pair<int, int> right=solve(root->right);
        ans.first=root->data + left.second + right.second;
        ans.second=max(left.first, left.second) + max(right.first, right.second);
        return ans;
    }
    public:
    int getMaxSum(Node *root){
        pair<int, int> ans=solve(root);
        return max(ans.first, ans.second);
    }
}; //solution provided in video, best logic. At every node, we return a pair, in which the first element is the max sum obtained by including that no., and the second element is the max sum obtained by excluding that no.

class Solution{
    private:
    pair<int, int> solve(Node* root){
        if(root == NULL) return make_pair(0, 0);
        pair<int, int> ans;
        pair<int, int> ans1;
        pair<int, int> ans2;
        pair<int, int> ans3;
        pair<int, int> ans4;
        if(root->left != NULL) ans1 = solve(root->left->left);
        if(root->left != NULL) ans2 = solve(root->left->right);
        if(root->right != NULL) ans3 = solve(root->right->left);
        if(root->right != NULL) ans4 = solve(root->right->right);
        int a = max(ans1.first, ans1.second);
        int b = max(ans2.first, ans2.second);
        int c = max(ans3.first, ans3.second);
        int d = max(ans4.first, ans4.second);
        ans.first = a + b + c + d + root->data;
        pair<int, int> ans5 = solve(root->left);
        pair<int, int> ans6 = solve(root->right);
        int h = max(ans5.first, ans5.second);
        int i = max(ans6.first, ans6.second);
        ans.second = h + i;
        return ans;
    }
    public:
    int getMaxSum(Node* root){
        pair<int, int> p = solve(root);
        return max(p.first, p.second);
    }
}; //absolutely correct code, but gave TLE after 120/231 cases.

class Solution{
    private:
    int solve(Node* root){
        if(root == NULL) return 0;
        int a = 0, b = 0, c = 0, d = 0;
        if(root->left != NULL) a = solve(root->left->left);
        if(root->left != NULL) b = solve(root->left->right);
        if(root->right != NULL) c = solve(root->right->left);
        if(root->right != NULL) d = solve(root->right->right);
        int ans1 = root->data + a + b + c + d;
        int e = solve(root->left);
        int f = solve(root->right);
        int ans2 = e + f;
        return max(ans1, ans2);
    }
    public:
    int getMaxSum(Node* root){
        return solve(root);
    }
}; //simpler version of the above code, and also gave TLE after 120/231 cases.

class Solution{
    private:
    int solve(Node* root, bool canbetaken){
        if(root == NULL) return 0;
        int include = 0, exclude = 0, ans = 0;
        if(canbetaken){
            include = root->data + solve(root->left, false) + solve(root->right, false);
            exclude = solve(root->left, true) + solve(root->right, true);
        }
        else ans = solve(root->left, true) + solve(root->right, true);
        return max(ans, max(include, exclude));
    }
    public:
    int getMaxSum(Node* root){
        return solve(root, true);
    }
}; //little modification, but also gave TLE after 120/231 cases.

int main(){
    return 0;
}