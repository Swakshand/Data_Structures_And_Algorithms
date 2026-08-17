#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/longest-common-prefix_2090383?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
string longestCommonPrefix(vector<string> &arr, int n){
    string ans="";
    int mini=INT_MAX;
    for(int i=0; i<n; i++){
        if(arr[i].length() < mini){
            mini=arr[i].length();
        }
    }
    string ref=arr[0];
    bool check;
    for(int i=0; i<mini; i++){
        check=true;
        for(int j=0; j<n; j++){
            if(ref[i] != arr[j][i]){
                check=false;
                break;
            }
        }
        if(check==true) ans.push_back(ref[i]);
        else break;
    }
    return ans;
} //brute force approach written by me, accepted with 81% faster
//TC: O(N*L), where n is the size of array, and l is the size of smallest word
//SC: O(1), or O(L), where l is the size of string ans.


class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;
    int num_of_child;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++) children[i]=NULL;
        isTerminal=false;
        num_of_child=0;
    }
};
class Trie{
    public:
    Trienode* root;
    Trie(){
        root=new Trienode('\0');
    }
    /** Inserts a word into the trie. */
    void insertUtil(Trienode* root, string word){
        if(word.length()==0){
            root->isTerminal=true;
            return;
        }
        Trienode* child;
        int index=word[0]-'a';
        if(root->children[index] != NULL){
            child=root->children[index];
        }
        else{
            child=new Trienode(word[0]);
            root->children[index]=child;
            root->num_of_child++;
        }
        insertUtil(child, word.substr(1));
    }
    void insert(string word){
        insertUtil(root, word);
    }
    string longestpreffix(Trienode* root, string& ans){
        if((root->isTerminal==true) || ((root->num_of_child) > 1)){
            return ans;
        }
        Trienode* child;
        for(int i=0; i<26; i++){
            if (root->children[i] != NULL) {
                child = root->children[i];
                ans.push_back(child->data);
                break;
            }
        }
        return longestpreffix(child, ans);
    }
    string longpref(string ans){
        return longestpreffix(root, ans);
    }
};
string longestCommonPrefix(vector<string> &arr, int n){
    string ans="";
    Trie *t=new Trie();
    for(int i=0; i<n; i++){
        t->insert(arr[i]);
    }
    return t->longpref(ans);
} //Written by me, but gave TLE



class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;
    int num_of_child;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++) children[i]=NULL;
        isTerminal=false;
        num_of_child=0;
    }
};
class Trie{
    public:
    Trienode* root;
    Trie(){
        root=new Trienode('\0');
    }
    /** Inserts a word into the trie. */
    void insertUtil(Trienode* root, string word){
        if(word.length()==0){
            root->isTerminal=true;
            return;
        }
        Trienode* child;
        int index=word[0]-'a';
        if(root->children[index] != NULL){
            child=root->children[index];
        }
        else{
            child=new Trienode(word[0]);
            root->children[index]=child;
            root->num_of_child++;
        }
        insertUtil(child, word.substr(1));
    }
    void insert(string word){
        insertUtil(root, word);
    }
    string longestpreffix(Trienode* root, string& ans, string ref, int index){
        if((root->isTerminal==true) || ((root->num_of_child) > 1)){
            return ans;
        }
        Trienode* child;
        int i=ref[index]-'a';
        child = root->children[i];
        ans.push_back(child->data);
        return longestpreffix(child, ans, ref, index+1);
    }
    string longpref(string ans, string ref, int index){
        return longestpreffix(root, ans, ref, index);
    }
};
string longestCommonPrefix(vector<string> &arr, int n){
    string ans="";
    Trie *t=new Trie();
    for(int i=0; i<n; i++){
        t->insert(arr[i]);
    }
    return t->longpref(ans, arr[0], 0);
} //just a bit more faster logically, but still gave TLE

class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;
    int num_of_child;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++) children[i]=NULL;
        isTerminal=false;
        num_of_child=0;
    }
};
class Trie{
    public:
    Trienode* root;
    Trie(){
        root=new Trienode('\0');
    }
    /** Inserts a word into the trie. */
    void insertUtil(Trienode* root, string word){
        if(word.length()==0){
            root->isTerminal=true;
            return;
        }
        Trienode* child;
        int index=word[0]-'a';
        if(root->children[index] != NULL){
            child=root->children[index];
        }
        else{
            child=new Trienode(word[0]);
            root->children[index]=child;
            root->num_of_child++;
        }
        insertUtil(child, word.substr(1));
    }
    void insert(string word){
        insertUtil(root, word);
    }

    int count(Trienode* root){
        if(root->num_of_child == 0 or root->num_of_child > 1 or root->isTerminal == true) return 0;
        Trienode* child;
        for(int i=0; i<26; i++){
            if(root->children[i] != NULL){child = root->children[i]; break;}
        }
        return (1 + count(child));
    }
    int cnt(){
        return count(root);
    }
};
string longestCommonPrefix(vector<string> &arr, int n){
    string ans="";
    Trie *t = new Trie();
    for(int i=0; i<n; i++){
        t->insert(arr[i]);
    }
    int num = t->cnt();
    for(int i=0; i<num; i++) ans.push_back(arr[0][i]);
    return ans;
} //written by me, absolutely correct, but gave TlE on only 1 TC.


class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;
    int num_of_child;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++) children[i]=NULL;
        isTerminal=false;
        num_of_child=0;
    }
};
class Trie{
    public:
    Trienode* root;
    Trie(){
        root=new Trienode('\0');
    }
    /** Inserts a word into the trie. */
    void insertUtil(Trienode* root, string word){
        if(word.length()==0){
            root->isTerminal=true;
            return;
        }
        Trienode* child;
        int index=word[0]-'a';
        if(root->children[index] != NULL){
            child=root->children[index];
        }
        else{
            child=new Trienode(word[0]);
            root->children[index]=child;
            root->num_of_child++;
        }
        insertUtil(child, word.substr(1));
    }
    void insert(string word){
        insertUtil(root, word);
    }
    void lcp(string str, string& ans){
        for(int i=0; i<str.length(); i++){
            if(root->isTerminal == true) break;
            char ch=str[i];
            if(root->num_of_child == 1){
                ans.push_back(ch);
                //then move forward
                int index=ch-'a';
                root=root->children[index];
            }
            else break;
        }
    }
};
string longestCommonPrefix(vector<string> &arr, int n){
    string ans="";
    Trie *t=new Trie();
    for(int i=0; i<n; i++){
        t->insert(arr[i]);
    }
    t->lcp(arr[0], ans);
    return ans;
} //solution provided in the video
int main(){
    return 0;
}