#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q1) Kth largest sum subarray:
//https://www.naukri.com/code360/problems/k-th-largest-sum-contiguous-subarray_920398?leftPanelTab=0&leftPanelTabValue=SUBMISSION
//approach 1: Store all possible sums of subarrays in a vector, then sort the vector, and return the k-1 th element. TC: O(N*N*logN) and SC: O(N*N)

//approach 2: Similar to approach 1, just use priority queue instead of a vector.
int getKthLargest(vector<int>& arr, int k){
	int n = arr.size();
	priority_queue<int> pq;
	for(int i=0; i<n; i++){
		int sum = 0;
		for(int j=i; j<n; j++){
			sum += arr[j];
			pq.push(sum);
		}
	}
	for(int i=0; i<k-1; i++) pq.pop();
	return pq.top();
}

//approach 3: We use a min heap, to reduce SC to O(K):
int getKthLargest(vector<int>& arr, int k){
	int n = arr.size();
	priority_queue<int, vector<int>, greater<int>> pq;
	for(int i=0; i<n; i++){
		int sum = 0;
		for(int j=i; j<n; j++){
			sum += arr[j];
			if(pq.size() < k) pq.push(sum);
			else{
				if(sum >= pq.top()){
					pq.pop();
					pq.push(sum);
				}
			}
		}
	}
	return pq.top();
}

//Q2) Merge K-Sorted Arrays:
//https://www.naukri.com/code360/problems/merge-k-sorted-arrays_975379?leftPanelTab=0
//approach 1: Push all arrays into one vector and sort that vector

//approach 2: Push all elements of all arrays into a min heap, and then push all elements from that min heap into a vector and return it.

//approach 3: 
class Compare{
    public:
    bool operator()(vector<int>& a, vector<int>& b){
        return (a[0] > b[0]);
    }
};
vector<int> mergeKSortedArrays(vector<vector<int>>& kArrays, int k){
    vector<int> ans;
    priority_queue<vector<int>, vector<vector<int>>, Compare> pq;
    for(int i=0; i<k; i++){
        if(!kArrays[i].empty()) pq.push({kArrays[i][0], i, 0}); //element, vector no., row no.
    }
    while(!pq.empty()){
        vector<int> v = pq.top();
        pq.pop();
        int num = v[0], v_no = v[1], idx = v[2];
        ans.push_back(num);
        if(idx + 1 < kArrays[v_no].size()) pq.push({kArrays[v_no][idx + 1], v_no, idx + 1});
    }
    return ans;
} //TC: O(N*K*log(N*K)) and SC: O(K)

//Q3) Merge K sorted Link Lists:
//https://www.naukri.com/code360/problems/merge-k-sorted-lists_992772?leftPanelTab=0
//approach 1: Brute-Force: Insert all elements of all LLS into a vector of size N*K, then sort this vector, then join all LLS, and finally assign all
//elements in sorted array to the corresponding nodes of the joined LL. TC: O(N*K*log(N*K)) + O(2*N*K) and SC: O(N*K).

//approach 2: Similar to prev Q
class Node{
public:
    int data;
    Node *next;
    Node(){
        this->data = 0;
        next = NULL;
    }
    Node(int data){
        this->data = data; 
        this->next = NULL;
    }
    Node(int data, Node* next){
        this->data = data;
        this->next = next;
    }
};
#include<bits/stdc++.h>
class compare{
    public:
    bool operator()(Node* a, Node* b){
        return (a->data > b->data);
    }
};
Node* mergeKLists(vector<Node*>& listArray){
    Node* head = NULL;
    Node* tail = NULL;
    priority_queue<Node*, vector<Node*>, compare> pq;
    for(int i=0; i<listArray.size(); i++) pq.push(listArray[i]);
    while(!pq.empty()){
        Node* h = pq.top();
        pq.pop();
        if(head == NULL){
            head = h;
            tail = h;
        }
        else{
            tail->next = h;
            tail = h;
        }
        if(h->next != NULL) pq.push(h->next);
    }
    return head;
}

int main(){
    return 0;
}