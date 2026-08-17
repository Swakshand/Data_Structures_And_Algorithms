#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
class heap{ //Max Heap
    public:
    int arr[100];
    int size = 0;

    heap(){
        arr[0] = -1;
        size = 0;
    }

    void insert(int val){ //TC of insertion in heap: O(logN)
        size = size + 1;
        int index = size;
        arr[index] = val;
        while(index > 1){
            int parent = index/2;
            if(arr[parent] < arr[index]){
                swap(arr[parent], arr[index]);
                index = parent;
            }
            else return;
        }
    }

    void print(){
        for(int i=1; i<=size; i++) cout<<arr[i]<<" ";
        cout<<endl;
    }

    //Deletion: We alw try to delete the root node. First we swap/replace the last node in array with the 1st node.
    //Then, remove/delete last node. Then we propogate root node to its correct position by comparing & swaping.
    void deleteFromHeap(){ //TC: O(logN)
        if(size == 0){
            cout<<"nothing to delete";
            return;
        }
        arr[1] = arr[size];
        size--;

        int i = 1;
        while(i<size) {
            int leftIndex = 2*i;
            int rightIndex = 2*i + 1;
            if(leftIndex < size && arr[i] < arr[leftIndex]){
                swap(arr[i], arr[leftIndex]);
                i = leftIndex;
            }
            else if(rightIndex < size && arr[i] < arr[rightIndex]){
                swap (arr[i], arr[rightIndex]);
                i = rightIndex;
            }
            else return;
        }
    }

    //Heapify algo: Convert an array into heap.
    //In a heap (or CBT), the indices of leaf nodes in array are from (n/2 + 1)th to nth index, where n is size of array. So, we dont need
    //to process these nodes, as leaf nodes are also heaps individually.
    //So, ek individual node ko uske shi jagah pr leke jana heapify wale func ka kaam hai.
};

void heapify(int arr[], int n, int i){ //TC: O(logN)
    int largest = i;
    int leftchild = 2*i, rightchild = (2*i)+1;
    if(leftchild < n and arr[leftchild] > arr[largest]) largest = leftchild;
    if(rightchild < n and arr[rightchild] > arr[largest]) largest = rightchild;
    if(largest != i) {swap(arr[largest], arr[i]); heapify(arr, n, largest);}
}

//Q) Build Min Heap: https://www.naukri.com/code360/problems/build-min-heap_1171167?leftPanelTab=0 
void heapify(vector<int>& arr, int n, int i){
    int smallest = i, leftchild = (2*i) + 1, rightchild = (2*i) + 2;
    if(leftchild <= n and arr[leftchild] < arr[smallest]) smallest = leftchild;
    if(rightchild <= n and arr[rightchild] < arr[smallest]) smallest = rightchild;
    if(smallest != i){
        swap(arr[i], arr[smallest]);
        heapify(arr, n, smallest);
    }
}
vector<int> buildMinHeap(vector<int> &arr){
    int n = arr.size();
    for(int i=(n/2)-1; i>=0; i--) heapify(arr, n, i);
    return arr;
} //Hence, TC of building a heap is O(N)

//Heap Sort: TC: O(NlogN)
void heapSort(int arr[], int n){
    //1st step: Convert the array into Heap.
    //2nd step: Apply the heapsort logic as:
    int size = n;
    while(size > 1){
        swap(arr[size], arr[1]);
        size--;
        heapify(arr, size, 1);
    }
}
//In question, 1st we will build heap, then apply heap sort logic.

int main(){
    //Heap is a Complete Binary Tree(CBT) that comes with a Heap Order property.
    //CBT is a BT in which every level is completely filled except the last level, & nodes are always added from the left, or nodes 
    //always lean towards the left. There are 2 types of heaps, max heap & min heap. In max heap, children of every node should be
    //smaller than the parent node. Similarly, in min heap, children of every node should be greater than the parent node.
    //We implement heap with the help of an array of size n+1, as 1st index is always empty.
    //If the parent node is at position i, then its left child will be at position 2*i & its right child will be at position 2*i + 1.
    //So, parent hamesha i/2 index pr milega.
    //if there is 0-based indexing in array, then left child is @(2i + 1), and right child is @(2i + 2) index resp.
    int arr[6] = {-1, 54, 53, 55, 52, 50};
    int n = 5;
    for(int i = n/2; i>0; i--){
        heapify(arr, n, i);
    }
    for(int i = 1; i<=n; i++){
        cout<<arr[i]<<" ";
    } cout<<endl;

    cout<<"using Priority Queue"<<endl;
    priority_queue<int> pq; //this is a max heap
    pq.push(4);
    pq.push(2);
    pq.push(5);
    pq.push(3);
    cout<<"element at top: "<<pq.top()<<endl;
    pq.pop();
    cout<<"element at top: "<<pq.top()<<endl;
    cout<<"size is: "<<pq.size()<<endl;
    cout<<"is it empty? "<<pq.empty();

    //To make min heap:
    priority_queue<int, vector<int>, greater<int>> minheap;
    minheap.push(4);
    minheap.push(2);
    minheap.push(5);
    minheap.push(3);
    cout<<"element at top: "<<minheap.top()<<endl;
    minheap.pop();
    cout<<"element at top: "<<minheap.top()<<endl;
    cout<<"size is: "<<minheap.size()<<endl;
    cout<<"is it empty? "<<minheap.empty();
    return 0;
}