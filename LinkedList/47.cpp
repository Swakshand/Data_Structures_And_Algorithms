#include<bits/stdc++.h>
using namespace std;

//reverse a doubly LL(V. Easy):
Node* reverseDLL(Node * head){
    if(head->next==NULL){
        return head;
    }
    Node* pre=NULL;
    Node* curr=head;
    Node* fwd=curr;
    while(curr!=NULL){
        fwd=curr->next;
        curr->next=pre;
        pre=curr;
        curr->prev=fwd;
        curr=fwd;
    }
    return pre;
}

//https://www.naukri.com/code360/problems/interview-shuriken-42-detect-and-remove-loop_241049?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_codestudio_lovebabbar28thjan&leftPanelTabValue=PROBLEM
//approach 1: use map<Node*, bool> isVisited to store nodes that are already visited, and when we get a visited node, return true.

//approach 2: floyd's cycle detection algo: using a slow and a fast pointer.
Node* floydDetectLoop(Node* head) {
    if(head == NULL) return NULL;
    Node* slow = head;
    Node* fast = head;
    while(slow != NULL && fast !=NULL){
        fast = fast -> next;
        if(fast != NULL) fast = fast -> next;
        slow = slow -> next;
        if(slow == fast) return slow;
    }
    return NULL;
}

//approach 3: to get starting node of a loop: Initialize slow and fast with head, and then traverse, When slow & fast meet, then
//again initialize slow with head, and then increment both slow and fast by 1 everytime. the node at which they meet is the starting node
//Brute force of this question is to use a map, as in approach 1.
//Must learn the logic behind this approach, ie, A, B, and C distance concept, explained from 30:00 in Vid-47.
Node* getStartingNode(Node* head) {
    if(head == NULL) return NULL;
    Node* intersection = floydDetectLoop(head);
    if(intersection == NULL) return NULL;
    Node* slow = head;
    while(slow != intersection) {
        slow = slow -> next;
        intersection = intersection -> next;
    }  
    return slow;
}

//approach 4: removing loop: self explanatory.
Node *removeLoop(Node *head){
    if( head == NULL) return NULL;
    Node* startOfLoop = getStartingNode(head);
    if(startOfLoop == NULL) return head;
    Node* temp = startOfLoop;
    while(temp -> next != startOfLoop) temp = temp -> next;
    temp -> next = NULL;
    return head;
}

int main(){
    return 0;
}