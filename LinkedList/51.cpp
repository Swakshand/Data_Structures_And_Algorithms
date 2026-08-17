#include<bits/stdc++.h>
using namespace std;
//Add two numbers represented by linked lists
//https://practice.geeksforgeeks.org/problems/add-two-numbers-represented-by-linked-lists/1
//approach 1: use insertathead.
class Solution{
    private:
    Node* reverse(Node* &head){
        Node* prev=NULL;
        Node* curr=head;
        Node* fwd=curr;
        while(curr!=NULL){
            fwd=curr->next;
            curr->next=prev;
            prev=curr;
            curr=fwd;
        }
        return prev;
    }
    void insertathead(Node* &head, int data){
        if(head==NULL){
            Node* temp=new Node(data);
            head=temp;
        }
        else{
            Node* temp=new Node(data);
            temp->next=head;
            head=temp;
        }
    }
    public:
    struct Node* addTwoLists(struct Node* first, struct Node* second){
        Node* newfirst=reverse(first);
        Node* newsecond=reverse(second);
        int carry=0, num=0, digit=0;
        Node* head=NULL;
        while(newfirst!=NULL && newsecond!=NULL){
            num=newfirst->data + newsecond->data + carry;
            digit=num%10;
            carry=num/10;
            insertathead(head, digit);
            newfirst=newfirst->next;
            newsecond=newsecond->next;
        }
        while(newfirst!=NULL){
            num=newfirst->data + carry;
            digit=num%10;
            carry=num/10;
            insertathead(head, digit);
            newfirst=newfirst->next;
        }
        while(newsecond!=NULL){
            num=newsecond->data + carry;
            digit=num%10;
            carry=num/10;
            insertathead(head, digit);
            newsecond=newsecond->next;
        }
        if(carry!=0){
            insertathead(head, carry);
        }
        return head;
    }
}; //exact same solution as required, faster than almost 95%.

//approach 2: use insertattail.
class Solution{
    private:
    struct Node* reverse(Node* &head){
        if(head==NULL or head->next==NULL) return head;
        Node* prev = NULL;
        Node* curr = head;
        Node* fwd = curr->next;
        while(curr != NULL){
            curr->next = prev;
            prev = curr;
            curr = fwd;
            if(fwd != NULL) fwd = fwd->next;
        }
        return prev;
    }
    public:
    struct Node* addTwoLists(struct Node* num1, struct Node* num2){
        while(num1->data == 0 and num1->next != NULL) num1 = num1->next;
        while(num2->data == 0 and num2->next != NULL) num2 = num2->next;
        Node* head1 = reverse(num1);
        Node* head2 = reverse(num2);
        int ans = 0, carry = 0;
        Node* temp = new Node(-1);
        Node* tail = temp;
        Node* new_node = NULL;
        while(head1!=NULL and head2!=NULL){
            ans = head1->data + head2->data + carry;
            if(ans > 9){
                ans = ans - 10;
                carry = 1;
            }
            else carry = 0;
            new_node = new Node(ans);
            tail->next = new_node;
            tail = new_node;
            head1 = head1->next;
            head2 = head2->next;
        }
        while(head1 != NULL){
            ans = head1->data + carry;
            if(ans > 9){
                ans = ans - 10;
                carry = 1;
            }
            else carry = 0;
            new_node = new Node(ans);
            tail->next = new_node;
            tail = new_node;
            head1 = head1->next;
        }
        while(head2 != NULL){
            ans = head2->data + carry;
            if(ans > 9){
                ans = ans - 10;
                carry = 1;
            }
            else carry = 0;
            new_node = new Node(ans);
            tail->next = new_node;
            tail = new_node;
            head2 = head2->next;
        }
        if(head1==NULL and head2==NULL and carry==1){
            new_node = new Node(1);
            tail->next = new_node;
            tail = new_node;
        }
        temp = temp->next;
        Node* head = reverse(temp);
        return head;
    }
}; //works fine.

//solution provied in video:
class Solution{
    private:
    Node* reverse(Node* head){
        Node* curr = head;
        Node* prev = NULL;
        Node* next = NULL;
        while(curr != NULL){
            next = curr -> next;
            curr -> next = prev;
            prev = curr;
            curr = next;
        }
        return prev;
    }
    void insertAtTail(struct Node* &head, struct Node* &tail, int val){
        Node* temp = new Node(val);
        //empty list
        if(head == NULL){
            head = temp;
            tail = temp;
            return;
        }
        else{
            tail -> next = temp;
            tail = temp;
        }
    }
    struct Node* add(struct Node* first, struct Node* second){
        int carry = 0;
        Node* ansHead = NULL;
        Node* ansTail = NULL;
        while(first != NULL || second != NULL || carry != 0){
            int val1 = 0;
            if(first != NULL) val1 = first -> data;
            int val2 = 0;
            if(second !=NULL) val2 = second -> data;
            int sum = carry + val1 + val2;
            int digit = sum%10;
            //create node and add in answer Linked List
            insertAtTail(ansHead, ansTail, digit);
            carry = sum/10;
            if(first != NULL) first = first -> next;
            if(second != NULL) second = second -> next;
        }
        return ansHead;
    }
    public:
    struct Node* addTwoLists(struct Node* first, struct Node* second){
        //step 1 -  reverse input LL
        first = reverse(first);
        second = reverse(second);
        //step2 - add 2 LL
        Node* ans = add(first, second);
        //step 3 
        ans = reverse(ans);
        return ans;
    }
};
int main(){
    return 0;
}