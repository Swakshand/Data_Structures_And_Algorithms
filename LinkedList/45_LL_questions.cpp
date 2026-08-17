#include<bits/stdc++.h>
using namespace std;

//Q) reverse a linkedlist: https://www.codingninjas.com/codestudio/problems/reverse-the-singly-linked-list_799897?source=youtube&campaign=Lovebabbarcodestudio_24thJan&leftPanelTab=1
//approach 1: iterative TC: O(n) and SC: O(1), using a Prev pointer and a forward pointer.
LinkedListNode<int> *reverseLinkedList(LinkedListNode<int> *head){
    if(head==NULL || head->next==NULL){
        return head;
    }
    LinkedListNode<int>* prev=NULL;
    LinkedListNode<int>* forward=head->next;
    while(forward != NULL){
        head->next=prev;
        prev=head;
        head=forward;
        forward=forward->next;
    }
    head->next=prev;
} //solution written by me, faster than 91%.

//approach 2: exact same as approach 1, but we implemented it recursively.
void reverse(Node* &head, Node* curr, Node* prev){
    if (curr == NULL){ //base case
        head = prev;
        return;
    }
    Node* forward = curr->next;
    reverse(head, forward, curr);
    curr ->next = prev;
}
Node* reverseLinkedList (Node *head){
    Node* curr = head;
    Node* prev = NULL; I
    reverse (head, curr, prev);
    return head;
}

//approach 3: using recursion: we made a fn. that reverses a LL, and stores the head of the reversed LL, and then links that
//reversed LL with its previous node(also feeded in the function).
void solve(LinkedListNode<int> *&head, LinkedListNode<int> *&prev, LinkedListNode<int> *&final_head){
    if(head->next == NULL){
        final_head = head;
        head->next = prev;
        return;
    }
    solve(head->next, head, final_head);
    head->next = prev;
}
LinkedListNode<int> *reverseLinkedList(LinkedListNode<int> *head){
    if(head == NULL or head->next == NULL) return head;
    LinkedListNode<int> *prev = NULL;
    LinkedListNode<int> *final_head = NULL;
    solve(head, prev, final_head);
    return final_head;
}

//approach 4:
LinkedListNode<int> *RLL(LinkedListNode<int> * &prev, LinkedListNode<int> * &head, LinkedListNode<int> * &forward){
    if(head==NULL){
        return prev;
    }
    forward=head->next;
    head->next=prev;
    prev=head;
    head=forward;
    return RLL(prev, head, forward);
}
LinkedListNode<int> *reverseLinkedList(LinkedListNode<int> *head){
    if(head==NULL || head->next==NULL){
        return head;
    }
    LinkedListNode<int> *prev=NULL;
    LinkedListNode<int> *forward=NULL;
    return RLL(prev, head, forward);
} //implemented it recursively. poor TC, but good logical practice

//approach 5: 3rd recursive solution(fastest one):
Node* rev1(Node* head){
    if(head==NULL || head->next==NULL){
        return head;
    }
    Node* chotahead=rev1(head->next);
    head->next->next=head;
    head->next=NULL;
    return chotahead;
}
LinkedListNode<int> *reverseLinkedList(LinkedListNode<int> *head){
    return rev1(head);
}


//Q) finding middle of a LL(v simple): https://www.codingninjas.com/codestudio/problems/middle-of-linked-list_973250?source=youtube&campaign=Lovebabbarcodestudio_24thJan&leftPanelTab=2
//approach 1: find the "size" of teh LL, and then forward the head by "size/2".
Node *findMiddle(Node *head){
    if(head->next==NULL){
        return head;
    }
    int count=0;
    Node* curr=head;
    while(curr!=NULL){
        curr=curr->next;
        count++;
    }
    int middle=(count/2)+1;
    count=1;
    while(true){
        if(count==middle){
            return head;
        }
        head=head->next;
        count++;
    }
}

//approach 2: use a fast pointer and a slow pointer, then return the slow pointer.
Node *findMiddle(Node *head){
    if(head->next==NULL){
        return head;
    }
    Node* curr=head;
    while(curr!=NULL && curr->next!=NULL){
        head=head->next;
        curr=curr->next;
        curr=curr->next;
    }
    return head;
} //more efficient solution written by me, as we have obtained the solution in single pass only
int main(){
    return 0;
}











LinkedListNode<int> *RLL(LinkedListNode<int> * &prev, LinkedListNode<int> * &head, LinkedListNode<int> * &forward){
    if(head==NULL){
        return prev;
    }
    forward=head->next;
    head->next=prev;
    prev=head;
    head=forward;
    return RLL(prev, head, forward);
}
LinkedListNode<int> *reverseLinkedList(LinkedListNode<int> *head){
    if(head==NULL || head->next==NULL){
        return head;
    }
    LinkedListNode<int> *prev=NULL;
    LinkedListNode<int> *forward=NULL;
    return RLL(prev, head, forward);