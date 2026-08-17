#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/clone-a-linked-list-with-next-and-random-pointer/1
//approach 1: Brute Force: O(N^2) time solution: here, first we cloned the LL with all the next pointers, then we checked for every node from starting,
//whether arb of that node is null or not. If not null, then using brute force approach, we assigned........
class Solution{
    public:
    Node *copyList(Node *head){
        Node* ptr = head->next;
        Node* newhead = new Node(head->data);
        Node* tail = newhead;
        Node* temp;
        while(ptr != NULL){
            temp = new Node(ptr->data);
            tail->next = temp;
            tail = temp;
            ptr = ptr->next;
        }
        ptr = head;
        Node* traveller = head;
        Node* p1 = newhead;
        Node* p2 = newhead;
        while(p1 != NULL){
            if(ptr->arb != NULL){
                while(traveller != ptr->arb){
                    traveller = traveller->next;
                    p2 = p2->next;
                }
                p1->arb = p2;
            }
            ptr = ptr->next;
            p1 = p1->next;
            p2 = newhead;
            traveller = head;
        }
        return newhead;
    }
};

//approach 2: TC: O(N), Auxiliary SC: O(N): first make a clone list, using only next pointers of original list, as in the 1st step of prev approach. Then, make a map<Node, Node>,
//to store the relation between the original node, to its correspondig new Node, & then then traverse the LL once again, to update random ptrs of the cloned LL.
class Solution{
    public:
    Node *copyList(Node *head){
        map<Node*, Node*> m;
        Node* ptr = head->next;
        Node* newhead = new Node(head->data);
        m[head] = newhead;
        Node* tail = newhead;
        Node* temp;
        while(ptr != NULL){
            temp = new Node(ptr->data);
            tail->next = temp;
            tail = temp;
            m[ptr] = tail;
            ptr = ptr->next;
        }
        ptr = head;
        Node* newptr = newhead;
        while(ptr != NULL){
            if(ptr->arb != NULL) newptr->arb = m[ptr->arb];
            ptr = ptr->next;
            newptr = newptr->next;
        }
        return newhead;
    }
};

//approach 3: Optimal approach: TC: O(N), Auxiliary SC: O(1): very simple. We just have to remove maps. So, what we do with the help, of maps, we just replicate in reality
//To see complete approach, watch approach 3 in video and try to code on your own.

int main(){
    return 0;
}