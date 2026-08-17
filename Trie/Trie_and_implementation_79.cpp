#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
class Trienode{
    public:
    char data;
    Trienode* children[26];
    bool isTerminal;

    Trienode(char ch){
        this->data=ch;
        for(int i=0; i<26; i++){
            children[i]=NULL;
        }
        isTerminal=false;
    }
};

class Trie{
    public:
    Trienode* root;

    Trie(){ //constructor function
        root=new Trienode('\0'); //we initialized the root node with null character
    }

    void insertUtil(Trienode* root, string word){
        if(word.length()==0){ //base case(mtlb saara ke saara characters ko insert kr chuke hain)
            root->isTerminal=true; //we have set the last character as terminal node.
            return;
        }
        //Assumption: all letter of word will be capital
        int index=word[0]-'A';
        Trienode* child;
        
        if(root->children[index] != NULL){ //if present
            child=root->children[index];
        }
        else{ //if absent, first we create the node
            child=new Trienode(word[0]);
            root->children[index]=child;
        }
        //after this, recursion will take care:
        insertUtil(child, word.substr(1));
    }
    void insertword(string word){
        insertUtil(root, word);
    } //TC of insertion is: O(l), where l is length of word

    //Functionality of search fn.
    bool searchUtil(Trienode* root, string word){
        if(word.length()==0){
            return root->isTerminal;
        }
        int index=word[0]-'A';
        Trienode* child;
        if(root->children[index] != NULL){
            child=root->children[index];
            return searchUtil(child, word.substr(1));
        }
        else return false;
    }
    bool search(string word){
        return searchUtil(root, word);
    } //TC of searching is: O(l), where l is length of word.

    //Functionality of deletion:
    //V Simple: if we want to delete any word, just search that word, and fo the last letter of that word, do isterminal=false
    void deleteUtil(Trienode* root, string word){
        if(word.length()==0){
            if(root->isTerminal==true){
                root->isTerminal=false;
            }
            else cout<<"the word is not present, so cant be deleted"<<endl;
            return;
        }
        int index=word[0]-'A';
        Trienode* child;
        if(root->children[index] != NULL){
            child=root->children[index];
            return deleteUtil(child, word.substr(1));
        }
        else cout<<"the word is not present, so cant be deleted"<<endl;
    }
    void remove(string word){
        deleteUtil(root, word);
    } //TC of removal is: O(l), where l is length of word.
};
int main(){
    //Hashmaps give O(1) TC in insertion, searching and deletion but only in avg. case, not in worse case.
    //in worse case, hashmaps also give TC of O(l)(where l is the length of word) in the above 3 operations
    //So, if we want to create a dictionary in which 3 operations, insertion, searching and deletion is possible, then TRIE is the best DS for doing so
    //we insert/search/delete words/stings in trie(trie is similar to tree)
    Trie *t=new Trie();
    t->insertword("ARM");
    t->insertword("DO");
    t->insertword("TIME");
    cout<<t->search("TIME")<<endl;
    cout<<t->search("TIM")<<endl;
    t->remove("ARM");
    cout<<t->search("ARM")<<endl;

    //So, if we want to make a dictionary, then both hashmap and trie perfom insertion/searching/deletion in O(l) time, still we use trie, bcz
    //in a hashmap, every word will take up full space for itself, but in trie, every word will not take up full space, bcz every character is a node. So, efficient space utilization in trie
    //also, trie is better in suggestingwords/phrases, eg: when we type "AR", the trie will suggest all possible words starting from AR, but for hashmap to do this, it will have to traverse entire hashmap, and do string comparision at every stage
    return 0;
}