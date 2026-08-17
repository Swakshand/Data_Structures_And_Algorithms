#include<bits/stdc++.h>
using namespace std;
//Q) remove duplicates from a sorted doubly LL:
//https://www.codingninjas.com/studio/problems/unique-sorted-list_2420283?leftPanelTab=1&campaign=YouTube_Lovebabbar29thJan

//my approach: make 2 pointers, traverse the entire DLL, and when p1->data = p2->data, delete p2, and then do p2=p1->next;
Node* removeDuplicates(Node *head){
    if(head->next == NULL) return head;
    Node* p1 = head;
    Node* p2 = head->next;
    while(p2 != NULL){
        if(p1->data == p2->data){
            p1->next = p2->next;
            if(p2->next != NULL) p2->next->prev = p1;
            p2->next = NULL;
            p2->prev = NULL;
            delete p2;
            p2 = p1->next;
        }
        else{
            p1=p1->next;
            p2=p2->next;
        }
    }
    return head;
}

//my approach 2: bogus(NI)
void deletenode(Node* &head){
    if(head->next==NULL){
        Node* temp=head;
        temp->prev->next=NULL;
        head=temp->prev;
        temp->prev=NULL;
        delete temp;
        return;
    }
    Node* temp=head;
    temp->next->prev=temp->prev;
    head=temp->next;
    temp->prev->next=head;
    temp->next=NULL;
    temp->prev=NULL;
    delete temp;
}
Node* removeDuplicates(Node* head){
    Node* curr=head->next;
    while(curr!=NULL){
        if(curr->prev->data == curr->data) deletenode(curr);
        else curr=curr->next;
    }
    return head;
} //absolutely correct solution, but gave TLE on one testcase

//my approach 3: just use one pointer, and no need to delete also
Node* removeDuplicates(Node* head){
    if(head->next==NULL) return head;
    Node* curr=head;
    Node* ptr;
    while((curr!=NULL) and (curr->next != NULL)){
        if(curr->data==curr->next->data){
            if(curr->next != NULL) ptr=curr->next->next;
            // delete(curr->next);
            if(ptr != NULL) ptr->prev=curr;
            curr->next=ptr;
        }
        else curr=curr->next;
    }
    return head;
}

//approach 4: correct answer given in video:
Node* removeDuplicates(Node* head){ //no need to delete.
    Node* cur=head;
    while(cur!=NULL && cur->next!=NULL){
        if(cur->next->data == cur->data) cur->next=cur->next->next;
        else cur=cur->next;
    }
    return head;
}

//must must read:
//https://www.codingninjas.com/studio/library/how-to-remove-duplicates-from-the-sorted-linked-list

//2 pointer approach to remove duplicates from a singly LL:
void removeduplicates(node* head){
    node *ptr1 =head;
    node *ptr2=head;
    while(ptr1!=nullptr){ //Traversing through the list.
        if(ptr1->data!=ptr2->data){ //Comparing the current node with the next node.
            ptr2->next=ptr1; //If a new node is found, skip the duplicates.
            ptr2=ptr1;
        }
        ptr1=ptr1->next; //Move the iterator to the next node.
    }
    if(ptr2!=ptr1){ //When the last node has duplicates.
        ptr2->next=nullptr;
    }
}
//solution to same question using maps:
void removeduplicates(node* head){
    unordered_map<int, bool> distinctnodes;
    node* curr=head; //To traverse through the nodes.
    while(curr){
        if(distinctnodes.find(curr->data)==distinctnodes.end()){ //If the current nodes is its first occurence
            cout<<curr->data<<" ";
        }
        distinctnodes[curr->data]=true; //Marked the node as visited.
        curr=curr->next;
    }
}

//Q) remove duplicates from an unsorted LL:
//https://www.codingninjas.com/studio/problems/remove-duplicates-from-unsorted-linked-list_1069331?source=youtube&campaign=YouTube_Lovebabbar29thJan&leftPanelTab=1
//approach 1: using maps
Node* removeDuplicates(Node* head){
    Node* curr = head;
    Node* nodetodelete;
    unordered_map<int, bool> m;
    m[head->data] = true;
    while(curr->next != NULL){
        if(m[curr->next->data] == true){
            nodetodelete = curr->next;
            curr->next = nodetodelete->next;
            nodetodelete->next = NULL;
            delete nodetodelete;
        }
        else{
            m[curr->next->data] = true;
            curr = curr->next;
        }
    }
    return head;
}

//approach 2: using sets:
Node* removeDuplicates(Node* head){
    if(head->next==NULL){
        return head;
    }
    unordered_set<int> s;
    s.insert(head->data);
    Node* ptr1=head->next;
    Node* ptr2=head;
    while(ptr1!=NULL){
        if(s.find(ptr1->data)==s.end()){
            s.insert(ptr1->data);
            ptr2->next=ptr1;
            ptr2=ptr1;
        }
        ptr1=ptr1->next;
    }
    ptr2->next=NULL;
    return head;
} //logically correct code written by me and was accepted
//TC:O(n) and SC:O(n), as we have used sets.

//approach 3: first sort the LL, then apply the code of remove duplicate from soted LL
//approach 4://we can also solve this question using nested loops(but tc will be poor), and using maps
//so, total 4 solutions discussed here.
int main(){
    return 0;
}