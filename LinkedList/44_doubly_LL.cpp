#include<bits/stdc++.h>
using namespace std;

class Node{
    public:
    int data;
    Node* prev;
    Node* next;
    
    Node(int data){ //constructor function
        this->data=data;
        this->prev=NULL;
        this->next=NULL;
    }

    ~Node(){
        int value=this->data;
        if(next != NULL){
            delete next;
            next=NULL;
        }
        cout<<"memory is free for node with data "<<value<<endl;
    }
};

void print(Node* head){ //traversing a LL
    Node* temp=head;
    while(temp != NULL){
        cout<<temp->data<<" ";
        temp=temp->next;
    }
    cout<<endl;
}

int getlength(Node* head){ //this fn gives the length of LL
    int count=0;
    Node* temp=head;
    while(temp!=NULL){
        count++;
        temp=temp->next;
    }
    return count;
}
void insertathead(Node* &head, int data){ //inserting tail here is not at all necessary, it is just for understanding
    if(head==NULL){ //ie, the LL is empty
        Node* temp=new Node(data);
        head=temp;
        // tail=temp;
    }
    else{
        Node* temp=new Node(data);
        temp->next=head;
        head->prev=temp;
        head=temp;
    }
} //we have created a doubly LL.

void insertattail(Node* &tail, int data){ //inserting head here is not at all necessary, it is just for understanding
    if(tail==NULL){ //ie, the LL is empty
        Node* temp=new Node(data);
        tail=temp;
        // head=temp;
    }
    else{
        Node* temp=new Node(data);
        tail->next=temp;
        temp->prev=tail;
        tail=temp;
    }
}
void insertatposition(Node* &tail, Node* &head, int position, int data){
    if(position==1){ //insert at starting
        insertathead(head, data);
        return;
    }
    Node* temp=head;
    int count=1;
    while(count < position-1){
        temp=temp->next;
        count++;
    }

    if(temp->next==NULL){ //if tail points to null, it means tht we are inserting after last pos, so this case, we also need to update the tail ptr, so we called insertattail function
        insertattail(tail, data);
        return;
    }
    Node* nodetoinsert=new Node(data); //creating a new node to store 'data'
    nodetoinsert->next=temp->next;
    temp->next->prev=nodetoinsert;
    temp->next=nodetoinsert;
    nodetoinsert->prev=temp;
}

void deletenode(int position, Node* &head, Node* &tail){
    if(position==1){ //deleting first/starting node
        Node* temp=head;
        temp->next->prev=NULL;
        head=temp->next;
        temp->next=NULL;
        delete temp;
    } //we need to handle the case for 1st node separately, as prev ptr is null for 1st node.
    else{
        Node* curr=head;
        Node* prev=NULL;
        int count=1;
        while(count<position){
            prev=curr;
            curr=curr->next;
            count++;
        }
        if(tail==curr){
            tail=prev;
        }
        curr->prev=NULL;
        prev->next=curr->next;
        curr->next=NULL;
        delete curr;
    }
}
int main(){
    Node* node1=new Node(10);
    Node* head=node1;
    Node* tail=node1;
    print(head);
    insertathead(head, 11);
    insertathead(head, 12);
    print(head);
    insertattail(tail, 9);
    insertatposition(tail, head, 2, 100);
    insertatposition(tail, head, 1, 110);
    insertatposition(tail, head, 7, 110); //mast chl rha hai
    cout<<getlength(head)<<endl;
    print(head);

    deletenode(7, head, tail); //if we delete the last element, then tail gives a garbage value, fix this, very easy
    print(head);
    cout<<"head "<<head->data<<endl;
    cout<<"tail "<<tail->data<<endl;
    return 0;
}