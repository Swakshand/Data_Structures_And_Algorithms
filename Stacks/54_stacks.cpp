#include<bits/stdc++.h>
using namespace std;
//stack is a data structure that follows LIFO(last in first out) principle
class stackk{ //here, we have implemented our own stack class, and not used STL
    public:  //properties of stack
        int *arr;
        int size;
        int top; //this shows the index of array

    stackk(int size){
        this->size=size;
        arr=new int[size];
        top=-1;
    }
    void push(int data){ //TC of push: O(1)
        if(size-top > 1){
            top++;
            arr[top]=data;
        }
        else{
            cout<<"stack overflow"<<endl;
        }
    }
    void pop(){ //TC of pop: O(1)
        if(top==-1){
            cout<<"stack underflow"<<endl;
            return;
        }
        top--;
    }
    int peak(){ //TC of peak: O(1)
        if(top>=0){
            return arr[top];
        }
        else{
            cout<<"stack is empty"<<endl;
            return -1;
        }
    }
    bool isempty(){  //TC of isempty: O(1)
        if(top==-1){
            return true;
        }
        else{
            return false;
        }
    }
};
int main(){
    stackk st(5);
    st.push(22);
    st.push(43);
    st.push(44);
    cout<<st.peak()<<endl;
    st.pop();
    cout<<st.peak()<<endl;
    st.pop();
    cout<<st.peak()<<endl;
    st.pop();
    cout<<st.peak()<<endl;

    if(st.isempty()){
        cout<<"stack is empty"<<endl;
    }
    else{
        cout<<"stack is not empty"<<endl;
    }
    /*
    //creation of stack using STL(vv simple)
    stack<int> s;
    //push operation
    s.push(2);
    s.push(3);
    //pop operation
    s.pop();
    cout << "Printing top element " << s.top() << endl;
    if(s.empty()){
        cout << "Stack is empty " << endl;
    }
    else{
        cout << "stack is not empty " << endl;
    }
    cout << "size of stack is " << s.size() << endl;
    */

   //Q) https://www.codingninjas.com/codestudio/problems/two-stacks_983634?leftPanelTab=0%3Fsource%3Dyoutube&campaign=YouTube_CodestudioLovebabbar5thfeb
#include <bits/stdc++.h> 
class TwoStack{
public:
    int *arr;
    int top1;
    int top2;
    int s;
    // Initialize TwoStack.
    TwoStack(int s) {
        this->s=s;
        arr=new int[2*s];
        top1=-2;
        top2=-1;
    }
    // Push in stack 1.
    void push1(int num) {
        if(top1 <= ((2*s)-4)){
            top1=top1+2;
            arr[top1]=num;
        }
    }
    // Push in stack 2.
    void push2(int num) {
        if(top2 <= ((2*s)-3)){
            top2=top2+2;
            arr[top2]=num;
        }
    }
    // Pop from stack 1 and return popped element.
    int pop1() {
        if(top1==-2){
            return -1;
        }
        else{
            int ans1=arr[top1];
            top1-=2;
            return ans1;
        }
    }
    // Pop from stack 2 and return popped element.
    int pop2() {
        if(top2==-1){
            return -1;
        }
        else{
            int ans2=arr[top2];
            top2-=2;
            return ans2;
        }
    }
}; //my code; works for a few test cases, but not on all, dont know why, it seems logically correct.... Also, the space complexity of this algo is v poor!

class TwoStack {
	int *arr;
    int top1;
    int top2;
    int size;
public:
    TwoStack(int s){
        this -> size = s;
        top1 = -1;
        top2 = s;
        arr = new int[s];
    }
    void push1(int num){
        if(top2 - top1 > 1 ){
            top1++;
            arr[top1] = num;
        } 
       
    }
    void push2(int num){
         if(top2 - top1 > 1 ){
            top2--;
            arr[top2] = num;
        } 
       
    }
    int pop1(){
		if( top1 >= 0){
            int ans = arr[top1];
            top1--;
            return ans;
        }
        else{
            return -1;
        }
    }
    int pop2(){
		if( top2 < size){
            int ans = arr[top2];
            top2++;
            return ans;
        }
        else{
            return -1;
        }
    }
}; //best possible solution space wize
    return 0;
}