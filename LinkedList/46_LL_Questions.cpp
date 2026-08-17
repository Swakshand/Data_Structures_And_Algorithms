#include<bits/stdc++.h>
using namespace std;
//*************************tough****************************
//Reverse LL in groups of K
//https://www.codingninjas.com/studio/problems/reverse-list-in-k-groups_983644?leftPanelTab=0%3Fsource%3Dyoutube&campaign=Lovebabbar_codestudio_26thjan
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

void insertathead(Node* &headrev, int data){
    if(headrev==NULL){
        Node* temp=new Node(data);
        headrev=temp;
    }
    else{
        Node* temp=new Node(data);
        temp->next=headrev;
        headrev=temp;
    }
}
int getlength(Node* head){
    int count=0;
    Node* temp=head;
    while(temp!=NULL){
        count++;
        temp=temp->next;
    }
    return count;
}
Node* kReverse(Node* head, int k){
    if(k==1){
        return head;
    }
    int length=getlength(head);
    Node* ptr=head;
    Node* headrev=new Node(ptr->data);
    for (int i = 2; i <= length; i++){
        ptr = ptr->next;
        insertathead(headrev, ptr->data);
    }
    Node* curr=head;
    for(int i=0; i<(length/k); i++){
        Node* temp=headrev;
        int reqpos=(length-((i*k)+k)+1);
        int count=1;
        for(int index=0; index<length; index++){
            if(count==reqpos){
                break;
            }
            temp=temp->next;
            count++;
        }
        for(int j=0; j<=k; j++){
            curr->data=temp->data;
            temp=temp->next;
            curr=curr->next;
        }
    }
    return head;
} //This code written by me is 100% logically correct on dry run on every type of input, but dont know why it gives no output
//to get the correct code, see my submission on leetcode

//best recursive approach according to me, and accepted on leetcode:
class Solution{
    private:
    void reverse(ListNode* &head){
        ListNode* prev = NULL;
        ListNode* curr = head;
        ListNode* fwd = curr->next;
        while(curr != NULL){
            curr->next = prev;
            prev = curr;
            curr = fwd;
            if(fwd != NULL) fwd = fwd->next;
        }
    }
    public:
    ListNode* reverseKGroup(ListNode* head, int k){
        ListNode* newhead = head;
        ListNode* p1 = newhead;
        ListNode* p2 = NULL;
        int i = 1;
        while(i < k){
            if(p1 != NULL) p1 = p1->next;
            else return head;
            i++;
        }
        if(p1 == NULL) return head;
        
        if(p1 != NULL) p2 = p1->next;
        if(p1 != NULL) p1->next = NULL;
        reverse(newhead);
        ListNode* second = reverseKGroup(p2, k);
        newhead->next = second;
        return p1;
    }
};

//Q) Is the LL circular:
//https://www.codingninjas.com/studio/problems/circularly-linked_1070232?source=youtube&campaign=Lovebabbar_codestudio_26thjan&leftPanelTab=1

//approach 1: traverse the entire LL, and when you encounter null, return false. else, when the data is same as head->data, check:
bool isCircular(Node* head){
    if((head==NULL) or (head->next==head)){ //for a single node LL.
        return true;
    }
    Node* ptr = head->next;
    while(ptr != NULL){
        if(ptr->data == head->data){
            if(ptr == head) return true;
            else return false;
        }
        ptr = ptr->next;
    }
    return false;
}

//approach 2: using a map<Node*, bool> isVisited map, to check whether each node is visited or not.
bool isCircular(Node* head){
    if((head==NULL) or (head->next==head)){
        return true;
    }
    // if(head->next==NULL){
    //     return false;
    // }
    // Node* ptr=head->next;
    // while(ptr!=head and ptr!=NULL){
    //     if(ptr->data == -1){
    //         return false;
    //     }
    //     ptr->data=-1;
    //     ptr=ptr->next;
    // }
    // if(ptr==head){
    //     return true;
    // }
    // if(ptr==NULL){
    //     return false;
    // }
    Node* ptr = head->next;
    map<Node*, bool> m;
    m[head] = true;
    while(ptr != NULL){
        if(m[ptr] == true) return true;
        else m[ptr] = true;
        ptr = ptr->next;
    }
    return false;
}
int main(){
    return 0;
}