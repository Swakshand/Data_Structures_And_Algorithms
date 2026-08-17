//both singly LL and doubly LL can be converted to Circular singly LL and Circular doubly LL resp.
#include<bits/stdc++.h>
using namespace  std;
class Node{
    public:
    int data;
    Node* next;

    Node(int data){ //constructor function
        this->data=data;
        this->next=NULL;
    }
    ~Node(){
        int value=this->data;
        if(this->next != NULL){
            delete next;
            next=NULL;
        }
        cout<<"memory is free for node with data "<<value<<endl;
    }
}; //in circular LL, we dont need to make head ptr separately, we can access the 1st and last node using the tail pointer only

void insertnode(Node* &tail, int element, int data){
    //assuming that the element is already present in the LL, in all cases
    if(tail==NULL){ //ie, when the list is empty
        Node* temp=new Node(data);
        tail=temp;
        temp->next=temp;
    }
    else{ //non empty list, and assuming that the element is already present in the LL, in all cases.
        Node* curr=tail;
        while(curr->data != element){
            curr=curr->next;
        } //if we got out of the loop, means we have found the element, and curr is pointing to the element
        Node* temp=new Node(data);
        temp->next=curr->next;
        curr->next=temp;
    }
}
void print(Node* tail){
    if(tail==NULL){
        cout<<"list is empty"<<"\n";
        return;
    }
    Node* temp=tail;
    // while(tail->next != temp){  //if there is only a single node, then we cant print that with this logic.
    //     cout<<tail->data<<" ";
    //     tail=tail->next;
    // }
    do{ //as dowhile loop atleast ek baar to execute hoga hi hoga
        cout<<tail->data<<" ";
        tail=tail->next;
    } while(tail != temp);
    cout<<endl;

    // Node* temp=tail;
    // cout<<temp->data<<" ";
    // temp=temp->next;
    // while(temp!=tail){
    //     cout<<temp->data<<" ";
    //     temp=temp->next;
    // } //this code should also work
}

void deletenode(Node* &tail, int value){
    if(tail==NULL){ //ie, list is already empty
        cout<<"list is empty "<<endl;
        return;
    }
    else{ //assuming that the value is present in the LL
        Node* prev=tail;
        Node* curr=prev->next;
        while(curr->data != value){
            prev=curr;
            curr=curr->next;
        }
        prev->next=curr->next;
        //for 1 node LL
        if(curr==prev){
            tail=NULL;
        }
        //for more than 1 node LL
        else if(tail==curr){
            tail=prev;
            // tail=curr->next; //we can also do this, this is more logical
        }
        curr->next=NULL;
        delete curr;
    }
}
int main(){
    Node* tail=NULL;
    insertnode(tail, 5, 3); //empty node me insert kr rhe hain
    print(tail);
    insertnode(tail, 3, 6);
    print(tail);
    insertnode(tail, 6, 7);
    print(tail);
    insertnode(tail, 6, 9);
    print(tail);
    deletenode(tail, 3);
    print(tail);
    return 0;
}