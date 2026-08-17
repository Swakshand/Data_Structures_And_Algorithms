#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Queue is a DS in which FIFO order is followed
class Queue{
    int* arr;
    int qfront;
    int rear; 
    int size;

    public:
    Queue(){
        size = 10000;
        arr = new int[size];
        qfront = 0;
        rear = 0;
    }
    /*----------------- Public Functions of Queue -----------------*/
    bool isEmpty(){
        if(qfront == rear) return true;
        else return false;
    }
    void enqueue(int data){
        if(rear == size) cout<<"Queue is Full"<<endl;
        else{
            arr[rear] = data;
            rear++;
        }
    }
    int dequeue(){
        if(qfront == rear) return -1;
        else{
            int ans=arr[qfront];
            arr[qfront] = -1;
            qfront++;
            if(qfront==rear){
                qfront = 0;
                rear = 0;
            }
            return ans;
        }
    }
    int front(){
        if(qfront == rear) return -1;
        else return arr[qfront];
    }
    //all of the above operations are done in O(1) time complexity!
};

//Implementation of a circular queue:
class CircularQueue{
    int *arr;
    int front;
    int rear;
    int size;
    
    public:
    CircularQueue(int n){ //constructor function
        this->size=n;
        arr=new int[size];
        front=rear=-1;
    }
    // Enqueues 'X' into the queue. Returns true if it gets pushed into the stack, and false otherwise.
    bool enqueue(int value){
        if((front==0 && rear==size-1) || (rear==(front-1)%(size-1))){ //to check whther queue is full
            return false;
        }
        else if(front==-1){ //the first element to push
			front=rear=0;      
        }
        else if((rear==size-1) && (front!=0)){
            rear=0; //to maintain cyclic nature
        }
        else{ //normal flow
            rear++;
        }
        arr[rear]=value;
        return true;
    }

    // Dequeues top element from queue. Returns -1 if the stack is empty, otherwise returns the popped element.
    int dequeue(){
        if(front==-1){ //to check queue is empty
            return -1;
        }
        int ans=arr[front];
        arr[front]=-1;
        if(front==rear){ //single element is present
            front=rear=-1;
        }
        else if(front==size-1){
            front=0; //to maintain cyclic nature
        }
        else{ //normal flow
            front++;
        }
        return ans;
    }
};

//Implementation of a Deque:
class Deque{
    int *arr;
    int size;
    int front;
    int rear;
    public:
    Deque(int n){
        this->size=n;
        arr=new int[size];
        front=-1;
        rear=-1;
    }

    // Pushes 'X' in the front of the deque. Returns true if it gets pushed into the deque, and false otherwise.
    bool pushFront(int x){
        if((front==0 && rear==size-1) || ((front!=0) && rear==(front-1)%(size-1))) return false;
        else if(front==-1) front=rear=0;
        else if((front==0) && (rear != (size-1))) front=size-1;
        else front--;
        arr[front]=x;
        return true;
    }

    // Pushes 'X' in the back of the deque. Returns true if it gets pushed into the deque, and false otherwise.
    bool pushRear(int x){
        if((front==0 && rear==size-1) || ((front!=0) && rear==(front-1)%(size-1))) return false;
        else if(front==-1) front=rear=0;
        else if((rear==size-1) && (front!=0)) rear=0;
        else rear++;
        arr[rear]=x;
        return true;
    }

    // Pops an element from the front of the deque. Returns -1 if the deque is empty, otherwise returns the popped element.
    int popFront(){
        if(front==-1){ //to check queue is empty
            return -1;
        }
        int ans=arr[front];
        arr[front]=-1;
        if(front==rear){ //single element is present
            front=rear=-1;
        }
        else if(front==size-1){
            front=0; //to maintain cyclic nature
        }
        else{ //normal flow
            front++;
        }
        return ans;
    }

    // Pops an element from the back of the deque. Returns -1 if the deque is empty, otherwise returns the popped element.
    int popRear(){
        if(front==-1){ //to check queue is empty
            return -1;
        }
        int ans=arr[rear];
        arr[rear]=-1;
        if(front==rear){ //single element is present
            front=rear=-1;
        }
        else if(rear==0){
            rear=size-1; //to maintain cyclic nature
        }
        else{ //normal flow
            rear--;
        }
        return ans;
    }

    // Returns the first element of the deque. If the deque is empty, it returns -1.
    int getFront(){
        if(front==-1) return -1;
        return arr[front];
    }

    // Returns the last element of the deque. If the deque is empty, it returns -1.
    int getRear(){
        if(front==-1) return -1;
        return arr[rear];
    }

    // Returns true if the deque is empty. Otherwise returns false.
    bool isEmpty(){
        if(front==-1) return true;
        return false;
    }

    // Returns true if the deque is full. Otherwise returns false.
    bool isFull(){
        if((front==0 && rear==size-1) || (rear==(front-1)%(size-1))) return true;
        return false;
    }
};

int main(){
    return 0;
}