#include<bits/stdc++.h>
using namespace std;
//how to implement a node:
class Node{
    public:
    int data;
    Node* next; //this is a pointer of type node, that points to the next node

    Node(int data){ //this is how we can define our own constructor fn. in LL node
        this->data=data;
        this->next=NULL;
    }

    ~Node(){ //this is our destructor fn.
        int value = this->data;
        //the below piece of code is used to free memory
        if(this->next != NULL){
            delete next;
            this->next=NULL;
        }
        cout<<"memory is free for node with data "<<value<<endl;
    }
};
void insertathead(Node* &head, int data){ //it is a must that we use &head and not just 'head', because we dont want to make copies, we want that changes should be made in our original LL only
    //first of all we create  a new node:
    if(head==NULL){ //ie, the LL is empty
        Node* temp=new Node(data);
        head=temp;
    }
    else{
        Node* temp=new Node(data);
        temp->next=head;
        head=temp;
    }
} //in this simple way we have created a new node before the existing node

void insertattail(Node* &tail, int data){
    if(tail==NULL){ //ie, the LL is empty
        Node* temp=new Node(data);
        tail=temp;
    }
    else{
        Node* temp=new Node(data);
        tail->next=temp;
        tail=temp;
    }
    // tail=tail->next; // both are same
} //in this simple way we have created a new node before the existing node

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
    temp->next=nodetoinsert;
} //this fn inserts an element b/w 2 elements. Note: this fn wont be able to add any element to the 1st position, as insert krne k liye hamesha prev wala element hona chahiye

//how to print a LL:
void print(Node* &head){
    Node* temp=head;
    while(temp != NULL){
        cout<<temp->data<<" ";
        temp = temp->next;
    }
    cout<<endl;
} //this is a function to print a LL

void deletenode(int position, Node* &head){
    if(position==1){ //deleting first/starting node
        Node* temp=head;
        head=head->next;
        //ab start node ka mem free kr rhe hain:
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
        prev->next=curr->next;
        curr->next=NULL;
        delete curr;
    }
}
int main(){
    //What is LL? ans-> it is a linear data str, formed using collection of different nodes. a node is a collection of data, and has the address of next node.
    //better and more optimal than vectors both in terms of space and time complexity. it is a dynamic data str(ie, we can grow or shrink it @ runtime). So there is no memory wastage
    //insertion and deletion is v. easy and efficient in case of LL, as we dont have to shift anything here, unlike arrays and vectors.
    //so here, we dont need contiguous mem locations, and data of LL is stored in heap memory. The pointer of 1st block of 1st node is called head pointer.
    //types of LL: singly LL, doubly LL, circular LL, circular doubly LL.

    Node* node1 = new Node(10); //we successfully created a new node, with pointer node1, in heap mem.
    cout<< node1->data <<endl;
    cout<< node1->next <<endl;

    //new pointer head pointing to node1:
    Node* head=node1;
    Node* tail=node1;
    print(tail);
    insertattail(tail, 11);
    print(tail);
    insertattail(tail, 13);
    print(tail);
    insertattail(tail, 14);
    print(tail);
    print(head);
    insertatposition(tail, head, 3, 12);
    print(head);
    insertatposition(tail, head, 6, 15); //so, the insertatposition fn can successfully insert element at last!
    print(head);
    cout<<"head: " << head->data <<endl;
    cout<<"tail: " << tail->data <<endl; //our all fcns work perfectly alright

    deletenode(6, head);
    print(head);
    cout<<"head: " << head->data <<endl;
    cout<<"tail: " << tail->data <<endl; //our all fcns work perfectly alright
    return 0;
}