#include<bits/stdc++.h>
using namespace std;
//Q) sort 0,1,2 in LL
//https://www.codingninjas.com/studio/problems/sort-linked-list-of-0s-1s-2s_1071937?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_Lovebabbar31stJan2021
//https://www.naukri.com/code360/problems/sort-linked-list-of-0s-1s-2s_1071937?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_Lovebabbar31stJan2021
//sort 0,1,2
//approach 1: we can use 2 nested for loops(exact process of sel sort).

//approach 2: we can store the count of no. of 0s(lets say 'a'), 1s('b'), and 2s('b'). Then we can replace first a elements with 0, and so on.

//but, if replacing data is not allowed, then we can replace pointers.
//approach 3: we can create 3 LLs, one of 0s, 2nd of 1s, and 3rd of 2s, and then merge them.
void insertattail(Node* &tail, int data){
    Node* temp=new Node(data);
    tail->next=temp;
    tail=temp;
}
Node* sortList(Node* head){
    Node* zerohead=new Node(-1);
    Node* zerotail=zerohead;
    Node* onehead=new Node(-1);
    Node* onetail=onehead;
    Node* twohead=new Node(-1);
    Node* twotail=twohead;
    Node* ptr=head;
    while(ptr!=NULL){
        if(ptr->data==0){
            insertattail(zerotail, 0);
        }
        else if(ptr->data==1){
            insertattail(onetail, 1);
        }
        else{
            insertattail(twotail, 2);
        }
        ptr=ptr->next;
    }
    if(onehead->next!=NULL){
        zerotail->next=onehead->next;
        onetail->next=twohead->next;
    }
    else{
        zerotail->next=twohead->next;
    }
    return zerohead->next;
} //my approach


void swapp(Node* &n1, Node* &n2){
    int temp=n1->data;
    n1->data=n2->data;
    n2->data=temp;
}
Node* sortList(Node* head){
    if(head->next==NULL){
        return head;
    }
    Node* ptr=head;
    int length=0;
    int two_count=0;
    while(ptr!=NULL){
        if(ptr->data==2){
            two_count+=1;
        }
        ptr=ptr->next;
        length+=1;
    }
    ptr=head;
    for(int i=0; i<(length-two_count); i++){
        ptr=ptr->next;
    }
    Node* low=head;
    Node* mid=head;
    Node* high=ptr;

    while(mid!=NULL){
        if(mid->data==1){
            mid=mid->next;
        }
        else if(mid->data==0){
            swapp(low, mid);
            low=low->next;
            mid=mid->next;
        }
        else{
            if(high!=NULL){
                swapp(mid, high);
                high=high->next;
            }
            else{
                mid=mid->next;
            }
        }
    }
    return head;
} //absolutely correct, 90% faster logical soluton written by me

void insertattail(Node* &tail, int data){
    Node* temp=new Node(data);
    tail->next=temp;
    tail=temp;
}
Node* sortList(Node* head){
    Node* zerohead=new Node(-1);
    Node* zerotail=zerohead;
    Node* onehead=new Node(-1);
    Node* onetail=onehead;
    Node* twohead=new Node(-1);
    Node* twotail=twohead;
    Node* ptr=head;
    while(ptr!=NULL){
        if(ptr->data==0){
            insertattail(zerotail, 0);
        }
        else if(ptr->data==1){
            insertattail(onetail, 1);
        }
        else{
            insertattail(twotail, 2);
        }
        ptr=ptr->next;
    }
    if(onehead->next!=NULL){
        zerotail->next=onehead->next;
        onetail->next=twohead->next;
    }
    else{
        zerotail->next=twohead->next;
    }
    return zerohead->next;
} //solution provided in video, faster than 90%.

//Q) merge 2 sorted LL
//https://www.codingninjas.com/studio/problems/merge-two-sorted-linked-lists_800332?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_Lovebabbar31stJan2021
//approach 1: make another LL, and use the same logic as merge sorted array. SC:O(n + m)
void insertattail(Node<int>* &tail, int data){
    Node<int>* n = new Node<int>(data);
    tail->next = n;
    tail = n;
}
Node<int>* sortTwoLists(Node<int>* first, Node<int>* second){
    if(first == NULL) return second;
    if(second == NULL) return first;
    Node<int>* p1 = first;
    Node<int>* p2 = second;
    Node<int>* head = new Node<int>(-1);
    Node<int>* tail = head;
    while(p1!=NULL and p2!=NULL){
        if(p1->data < p2->data){
            insertattail(tail, p1->data);
            p1 = p1->next;
        }
        else{
            insertattail(tail, p2->data);
            p2 = p2->next;
        }
    }
    if(p1 != NULL) tail->next = p1;
    if(p2 != NULL) tail->next = p2;
    return head->next;
}

//approach 2: SC:O(1): just change the pointers of p1 and p2
Node<int>* sortTwoLists(Node<int>* first, Node<int>* second){
    if(first == NULL) return second;
    if(second == NULL) return first;
    Node<int>* p1 = first;
    Node<int>* p2 = second;
    Node<int>* temp = new Node<int>(-1);
    Node<int>* ptr = temp;
    Node<int>* road = temp;
    while(p1!=NULL and p2!=NULL){
        if(p1->data < p2->data){
            road = p1->next;
            ptr->next = p1;
            ptr = p1;
            p1 = road;
        }
        else{
            road = p2->next;
            ptr->next = p2;
            ptr = p2;
            p2 = road;
        }
    }
    if(p1 != NULL) ptr->next = p1;
    if(p2 != NULL) ptr->next = p2;
    return temp->next;
}
//or:
ListNode* mergeTwoLists(ListNode* list1, ListNode* list2){
    if(list1==NULL) return list2;
    if(list2==NULL) return list1;
    ListNode* ans=new ListNode(-1);
    ListNode* ptr=ans;
    ListNode* p1=list1;
    ListNode* p2=list2;
    while((p1!=NULL) and (p2!=NULL)){
        if(p1->val <= p2->val){
            ptr->next=p1;
            ptr=p1;
            p1=p1->next;
        }
        else{
            ptr->next=p2;
            ptr=p2;
            p2=p2->next;
        }
    }
    if(p1 != NULL) ptr->next = p1;
    if(p2 != NULL) ptr->next = p2;
    return ans->next;
} //this is a better solution than the previous one, as it is an inplace solution, and O(1) in terms of SC.

//approach 3: //the best possible solution: there will be 2 pointers in LL1 and 1 pointer in LL2, alw try to see if we can adjust
//data of LL2 ptr bw dats of LL1 ptrs. Then increment both pointers accordingly.
Node<int>* sortTwoLists(Node<int>* first, Node<int>* second){
    Node<int>* prev;
    Node<int>* curr;
    Node<int>* ptr;
    Node<int>* fwd;
    Node<int>* head;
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
        Node<int>* temp;
        if((prev->data <= ptr->data) and (curr->data >= ptr->data)){
            temp = new Node<int>(ptr->data);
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
//please watch the video solution of this problem for better understanding, please!
//https://www.youtube.com/watch?v=ogmBt6f9hw8&t=28s
int main(){
    return 0;
}