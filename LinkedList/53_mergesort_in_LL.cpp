#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.naukri.com/code360/problems/mergesort-linked-list_630514?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_CodestudioLovebabbar5thfeb&leftPanelTabValue=SUBMISSION
node* solve(node* &first, node* &second){
    node* prev;
    node* curr;
    node* ptr;
    node* fwd;
    node* head;
    if(first->data <= second->data){
        head = first;
        prev = first;
        curr = first->next;
        ptr = second;
        fwd = second->next;
    }
    else{
        head = second;
        prev = second;
        curr = second->next;
        ptr = first;
        fwd = first->next;
    }
    while(curr!=NULL and ptr!=NULL){
        node* temp;
        if((prev->data <= ptr->data) and (curr->data >= ptr->data)){
            temp = new node(ptr->data);
            prev->next = temp;
            temp->next = curr;
            prev = temp;
            ptr->next = NULL;
            delete ptr;
            ptr = fwd;
            if(fwd != NULL) fwd = fwd->next;
        }
        else{
            prev = curr;
            curr = curr->next;
        }
    }
    if(curr == NULL) prev->next = ptr;
    return head;
}
node* mergeSort(node *head){
    if(head->next == NULL) return head;
    node* slow = head;
    node* fast = head;
    node* prev = slow;
    while(fast!=NULL and fast->next!=NULL){
        prev = slow;
        slow = slow->next;
        fast = fast->next;
        fast = fast->next;
    }
    prev->next = NULL;
    node* head1 = mergeSort(head);
    node* head2 = mergeSort(slow);
    node* ans = solve(head1, head2);
    return ans;
} //better than 3% in TC, and better than 96% in SC.

//approach 2: (almost same):
node* findMid(node* head) {
    node* slow = head;
    node* fast = head -> next;
    
    while(fast != NULL && fast -> next != NULL) {
        slow = slow -> next;
        fast = fast -> next -> next; 
    }
    return slow;
}

node* merge(node* left, node* right) {
    
    if(left == NULL) return right;
    if(right == NULL) return left;
    
    node* ans = new node(-1);
    node* temp = ans;
    
    //merge 2 sorted Linked List
    while(left != NULL && right != NULL) {
        if(left -> data < right -> data ) {
            temp -> next = left;
            temp = left;
            left = left -> next;
        }
        else
        {
            temp -> next = right;
            temp = right;
            right = right -> next;
        }
    }
    
    while(left != NULL) {
        temp -> next = left;
        temp = left;
        left = left -> next;
    }
    
    while(right != NULL) {
        temp -> next = right;
        temp = right;
        right = right -> next;
    }
    
    ans = ans -> next;
    return ans;
    
}
node* mergeSort(node *head) {
    //base case
    if( head == NULL || head -> next == NULL ) return head;

    // break linked list into 2 halvs, after finding mid
    node* mid = findMid(head);
    
    node* left = head;
    node* right = mid->next;
    mid -> next = NULL;
    
    //recursive calls to sort both halves
    left = mergeSort(left);
    right = mergeSort(right);
    
    //merge both left and right halves
    node* result = merge(left, right);

    return result;
}

//flatten a LL;
//https://www.naukri.com/code360/problems/flatten-a-linked-list_1112655?source=youtube&campaign=YouTube_CodestudioLovebabbar5thfeb
//approach 1: store all numbers in another LL, and then sort the LL.
Node* solve(Node* &first, Node* &second){
    Node* prev;
    Node* curr;
    Node* ptr;
    Node* fwd;
    Node* head;
    if(first->data <= second->data){
        head = first;
        prev = first;
        curr = first->next;
        ptr = second;
        fwd = second->next;
    }
    else{
        head = second;
        prev = second;
        curr = second->next;
        ptr = first;
        fwd = first->next;
    }
    while(curr!=NULL and ptr!=NULL){
        Node* temp;
        if((prev->data <= ptr->data) and (curr->data >= ptr->data)){
            temp = new Node(ptr->data);
            prev->next = temp;
            temp->next = curr;
            prev = temp;
            ptr->next = NULL;
            delete ptr;
            ptr = fwd;
            if(fwd != NULL) fwd = fwd->next;
        }
        else{
            prev = curr;
            curr = curr->next;
        }
    }
    if(curr == NULL) prev->next = ptr;
    return head;
}

Node* mergeSort(Node* &head){
    if(head->next == NULL) return head;
    Node* slow = head;
    Node* fast = head;
    Node* prev = slow;
    while(fast!=NULL and fast->next!=NULL){
        prev = slow;
        slow = slow->next;
        fast = fast->next;
        fast = fast->next;
    }
    prev->next = NULL;
    Node* head1 = mergeSort(head);
    Node* head2 = mergeSort(slow);
    Node* ans = solve(head1, head2);
    return ans;
}

Node* flattenLinkedList(Node* head){
	Node* newhead = new Node(-1);
	Node* ptr = head;
	Node* tail = newhead;
	Node* temp;
	Node* baby;
	while(ptr != NULL){
		baby = ptr;
		while(baby != NULL){
			temp = new Node(baby->data);
			tail->next = temp;
			tail = temp;
			baby = baby->child;
		}
		ptr = ptr->next;
	}
	Node* ans = mergeSort(newhead->next);
	return ans;
}

//approach 2: using recursion: make a fn. that takes a part of the LL, and then flattens it in a sorted manner, and then use concept
//of merge sorted LLs.
Node* mergesortedLL(Node* first, Node* second){
    if(first == NULL) return second;
    if(second == NULL) return first;
    Node* ans = new Node(-1);
    Node* tail = ans;
    while(first!=NULL and second!=NULL){
        if(first->data <= second->data){
            tail->child = first;
            tail = first;
            first = first->child;
        }
        else{
            tail->child = second;
            tail = second;
            second = second->child;
        }
    }
    if(first != NULL) tail->child = first;
    if(second != NULL) tail->child = second;
    return ans->child;
}
Node* flattenLinkedList(Node* head){
    if(head == NULL) return head;
    Node* nexthead = head->next;
    head->next = NULL;
    Node* sortedLL = flattenLinkedList(nexthead);
    Node* ans = mergesortedLL(head, sortedLL);
    return ans;
} //accepted with 61% better TC

//another 2 approaches discussed here: https://takeuforward.org/data-structure/flattening-a-linked-list/
int main(){
    return 0;
}