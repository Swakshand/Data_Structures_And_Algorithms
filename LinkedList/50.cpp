//leetcode Q) 234: check whether the given LL is palindrome
//https://leetcode.com/problems/palindrome-linked-list/

//approach 1: copy all elements of LL into a vector, and use 2 pointer approach to check whether it is a palindrome or not.

//approach 2: use a stack. Do Node* ptr = head, and iterate it len/2 times, and push all elements into a stack. Then again iterate
//ptr from len/2, and check if (ptr->data == stack.top()), then do stack.pop() & ptr = ptr->next, otherwise return false.
class Solution{
public:
    bool isPalindrome(ListNode* head){
        if(head->next==NULL) return 1;
        ListNode* ptr=head;
        int length=0;
        while(ptr!=NULL){
            ptr=ptr->next;
            length+=1;
        }
        ListNode* prev=NULL;
        ListNode* curr=head;
        ListNode* fwd=curr;
        int halflen=length/2;
        for(int i=0; i<halflen; i++){
            fwd=curr->next;
            curr->next=prev;
            prev=curr;
            curr=fwd;
        }
        head->next=fwd;
        head=prev;
        if(length & 1 == 1){
            fwd=fwd->next;
        }
        ListNode* check=head;
        for(int i=0; i<halflen; i++){
            if(check->val != fwd->val){
                return 0;
            }
            else{
                check=check->next;
                fwd=fwd->next;
            }
        }
        return 1;
    }
}; //code written by me, and explained in the solution video. Beats 90% of submissions

//approach 3: just reverse the 2nd half of the LL, and then iterate over the LL, & then iterate over the LL and check whether head->data == tail->data.
class Solution{
  public:
    bool isPalindrome(Node *head){
        if(head->next == NULL) return true;
        Node* tail = head;
        int length = 1;
        while(tail->next != NULL){
            tail = tail->next;
            length++;
        }
        Node* curr = head;
        int dist = (length + 1)/2, i = 1;
        Node* prev = NULL;
        while(i <= dist){
            prev = curr;
            curr = curr->next;
            i++;
        }
        prev->next = NULL;
        prev = NULL;
        Node* fwd = curr->next;
        while(curr != NULL){
            curr->next = prev;
            prev = curr;
            curr = fwd;
            if(fwd != NULL) fwd = fwd->next;
        }
        while(head != NULL and tail != NULL){
            if(head->data != tail->data) return false;
            head = head->next;
            tail = tail->next;
        }
        return true;
    }
}; //another code written by me