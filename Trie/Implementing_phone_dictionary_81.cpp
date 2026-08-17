#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/implement-a-phone-directory_1062666?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
vector<vector<string>> phoneDirectory(vector<string>& contactList, string &queryStr){
    vector<vector<string>> ans;
    vector<string> v;
    int n=contactList.size();
    for(int i=0; i<queryStr.length(); i++){
        string str=queryStr.substr(0, i+1);
        for(int j=0; j<n; j++){
            string part=contactList[j].substr(0, i+1);
            if(part==str) v.push_back(contactList[j]);
        }
        ans.push_back(v);
        v.clear();
    }
    return ans;
}

class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;
    int noc;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++) children[i]=NULL;
        isTerminal=false;
        noc=0;
    }
};
class Trie{
    public:
    Trienode* root;
    /* Initialize your data structure here. */
    Trie(){
        root=new Trienode('\0');
    }
    /* Inserts a word into the trie. */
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
            root->noc++;
        }
        insertUtil(child, word.substr(1));
    }
    void insert(string word){
        insertUtil(root, word);
    }
    /* Returns if the word is in the trie. */
    bool searchUtil(Trienode* root, string word){
        if(word.length()==0) return root->isTerminal;
        int index=word[0]-'a';
        Trienode* child;
        if(root->children[index] != NULL){
            child=root->children[index];
            return searchUtil(child, word.substr(1));
        }
        else return false;
    }
    bool search(string word){
        return searchUtil(root, word);
    }
    /* Returns if there is any word in the trie that starts with the given prefix. */
    bool startUtil(Trienode* root, string word){
        if(word.length()==0) return true;
        int index=word[0]-'a';
        Trienode* child;
        if(root->children[index] != NULL){
            child=root->children[index];
            return startUtil(child, word.substr(1));
        }
        else return false;
    }
    bool startsWith(string prefix){
        return startUtil(root, prefix);
    }

    void solve(Trienode* root, vector<string> &v, string s){
        if(root->noc == 0){
            v.push_back(s);
            return;
        }
        Trienode* child;
        for(int i=0; i<26; i++){
            if(root->children[i] != NULL){
                child=root->children[i];
                s.push_back(child->data);
                solve(root,v,s);
            }
        }
    }
    void findwordUtil(Trienode* root, string query, vector<string> &v, string s){
        if(root->isTerminal==true and s.length()>0){
            v.push_back(s);
        }
        if(query.length()==0){
            Trienode* c;
            for(int i=0; i<26; i++){
                if(root->children[i] != NULL){
                    c=root->children[i];
                    solve(c, v, s);
                }
            }
            return;
        }
        int index=query[0]-'a';
        Trienode* child=root->children[index];
        s.push_back(child->data);
        findwordUtil(child, query.substr(1), v, s);
    }
    void findword(string query, vector<string> &v){
        string s="";
        findwordUtil(root, query, v, s);
    }
};
vector<vector<string>> phoneDirectory(vector<string>& contactList, string &queryStr){
    vector<vector<string>> ans;
    vector<string> v;
    int n=contactList.size();
    Trie *t=new Trie();
    for(int i=0; i<n; i++){
        t->insert(contactList[i]);
    }
    for(int i=0; i<queryStr.length(); i++){
        string str=queryStr.substr(0, i+1);
        t->findword(str, v);
        ans.push_back(v);
        v.clear();
    }
    return ans;
} //runtime error


class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;
    int noc;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++) children[i]=NULL;
        isTerminal=false;
        noc=0;
    }
};
class Trie{
    public:
    Trienode* root;
    /** Initialize your data structure here. */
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
            root->noc++;
        }
        insertUtil(child, word.substr(1));
    }
    void insert(string word){
        insertUtil(root, word);
    }
    /** Returns if the word is in the trie. */
    bool searchUtil(Trienode* root, string word){
        if(word.length()==0) return root->isTerminal;
        int index=word[0]-'a';
        Trienode* child;
        if(root->children[index] != NULL){
            child=root->children[index];
            return searchUtil(child, word.substr(1));
        }
        else return false;
    }
    bool search(string word){
        return searchUtil(root, word);
    }
    /** Returns if there is any word in the trie that starts with the given prefix. */
    bool startUtil(Trienode* root, string word){
        if(word.length()==0) return true;
        int index=word[0]-'a';
        Trienode* child;
        if(root->children[index] != NULL){
            child=root->children[index];
            return startUtil(child, word.substr(1));
        }
        else return false;
    }
    bool startsWith(string prefix){
        return startUtil(root, prefix);
    }

    void solve(Trienode* root, string str, vector<string>& v){
        if(root->isTerminal == true){
            v.push_back(str);
        }
        if(root->noc==0) return;
        Trienode* child;
        for(int i=0; i<26; i++){
            if(root->children[i] != NULL){
                child=root->children[i];
                str.push_back(child->data);
                solve(child, str, v);
                str.pop_back();
            }
        }
    }
    void solve1(string str, vector<vector<string>>& ans){
        vector<string> v;
        string s="";
        int n=str.length();
        Trienode* child=this->root;
        for(int i=0; i<n; i++){
            int index=str[i]-'a';
            if(child->children[index] != NULL){
                child=child->children[index];
                s.push_back(str[i]);
                solve(child, s, v);
                ans.push_back(v);
                v.clear();
            }
            else{
                break;
            }
        }
        return;
    }
};
vector<vector<string>> phoneDirectory(vector<string>&contactList, string &queryStr){
    Trie *t=new Trie();
    int n=contactList.size();
    for(int i=0; i<n; i++){
        t->insert(contactList[i]);
    }
    vector<vector<string>> ans;
    t->solve1(queryStr, ans);
    return ans;
} //soln. written by me, better than 100%
int main(){
    string str="abcdef";
    str.pop_back();
    cout<<str<<endl;
    return 0;
}