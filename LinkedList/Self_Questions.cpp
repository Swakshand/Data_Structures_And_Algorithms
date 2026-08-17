#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//reverse a doubly LL:
//https://www.naukri.com/code360/problems/reverse-a-doubly-linked-list_1116098
Node* reverseDLL(Node* head){
    Node* past = head->prev;
    Node* curr = head;
    Node* fwd = head->next;
    while(curr != NULL){
        curr->next = past;
        curr->prev = fwd;
        past = curr;
        curr = fwd;
        if(fwd != NULL) fwd = fwd->next;
    }
    return past;
}

//reverse a singly LL by index:
//https://leetcode.com/problems/reverse-linked-list-ii/description/
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        if(left == right) return head;
        ListNode* left_p = head;
        ListNode* right_p = head;
        ListNode* ptr = head;
        ListNode* curr = head;
        ListNode* prev = head;
        ListNode* fwd = head;
        int l_count = 1, r_count = 1;
        if(left == 1){
            // while(l_count < (left - 1)){
            //     ptr = ptr->next;
            //     l_count++;
            // }
            // left_p = ptr->next;
            right_p = left_p;
            while(r_count <= (right - left)){
                right_p = right_p->next;
                r_count++;
            }
            prev = left_p;
            curr = prev->next;
            fwd = curr->next;
            int i=0;
            while(i < (right-left)){
                curr->next = prev;
                prev = curr;
                curr = fwd;
                if(fwd != NULL) fwd = fwd->next;
                i++;
            }
            // ptr->next = right_p;
            left_p->next = curr;
            head = right_p;
        }
        else{
            while(l_count < (left - 1)){
                ptr = ptr->next;
                l_count++;
            }
            left_p = ptr->next;
            right_p = left_p;
            while(r_count <= (right - left)){
                right_p = right_p->next;
                r_count++;
            }
            prev = left_p;
            curr = prev->next;
            fwd = curr->next;
            int i=0;
            while(i < (right-left)){
                curr->next = prev;
                prev = curr;
                curr = fwd;
                if(fwd != NULL) fwd = fwd->next;
                i++;
            }
            ptr->next = right_p;
            left_p->next = curr;
        }
        return head;
    }
}; //better than 51% in TC, and 89% in SC.
int main(){
    return 0;
}