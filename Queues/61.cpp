#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q1) Reverse a Queue:
//Approach 1: we can reverse the queue using a stack. TC and SC:O(N)
//Approach 2: using recursion: Same TC and SC.
class Solution{
    public:
    queue<int> rev(queue<int> q){
        if(q.size() == 1) return q;
        int num = q.front();
        q.pop();
        queue<int> ans = rev(q);
        ans.push(num);
        return ans;
    }
};

//*********************TOUGH*************************
//https://practice.geeksforgeeks.org/problems/first-negative-integer-in-every-window-of-size-k3345/1
//First negative integer in every window of size k

//approach 1: Brute force: TC:O(N*K) ans SC:O(1).

//approach 2: using implementation: traverse the array from back, and then bla bla bla.......
void solve(vector<long long>& A, int N, int K, int& index){
    if(index < 0) return;
    int num = A[index], p = index - K;
    index = index-1;
    while((index > p) and (index >= 0)){
        if(A[index] >= 0) A[index] = num;
        else break;
        index--;
    }
}
vector<long long> printFirstNegativeInteger(long long int A[], long long int N, long long int K){
    vector<long long> ans(N-K+1, 0);
    vector<long long> AA;
    for(int i=0; i<N; i++) AA.push_back(A[i]);
    int index = N-1;
    while(index >= 0){
        if(AA[index] < 0){
            solve(AA, N, K, index);
        }
        else{
            AA[index] = 0;
            index--;
        }
    }
    for(int i=(N-K); i>=0; i--){
        if(AA[i] < 0) ans[i] = AA[i];
    }
    return ans;
}

//approach 3: using a deque: handle first case separately. Make a deque and enter first k elements into it. Then, if d.front > 0, pop it from deque.
//else, push that element into the vector. See rest of the code:
vector<long long> printFirstNegativeInteger(long long int A[], long long int N, long long int K){
    deque<int> d;
    for(int i=0; i<K; i++) d.push_back(A[i]);
    vector<long long> ans;
    while(!d.empty()){
        if(d.front() < 0){
            ans.push_back(d.front());
            break;
        }
        else d.pop_front();
    }
    if(d.empty()) ans.push_back(0); //we handle first case separately
    int index = K;
    while(index < N){
        d.push_back(A[index]);
        if(d.size() > K) d.pop_front();
        while(!d.empty()){
            if(d.front() < 0){
                ans.push_back(d.front());
                break;
            }
            else d.pop_front();
        }
        if(d.empty()) ans.push_back(0);
        index++;
    }
    return ans;
} //TC:O(N), SC:O(K).

//Most Optimal code: TC:O(N), Aux SC:O(K)
vector<long long> printFirstNegativeInteger(long long int A[], long long int N, long long int K){
    vector<long long> ans;
    deque<int> d;
    int i=0, j=K-1;
    for(int i=0; i<K; i++){if(A[i] < 0) d.push_back(A[i]);}
    while(j < N){
        if(d.empty()) ans.push_back(0);
        else ans.push_back(d.front());
        if(d.front() == A[i]) d.pop_front();
        i++; j++;
        if(A[j] < 0) d.push_back(A[j]);
    }
    return ans;
}

//********************************v. easy*****************************
//https://practice.geeksforgeeks.org/problems/reverse-first-k-elements-of-queue/1
//Reverse First K elements of Queue
queue<int> modifyQueue(queue<int> q, int k){
    int size=q.size();
    stack<int> s;
    for(int i=0; i<k; i++){
        int element=q.front();
        s.push(element);
        q.pop();
    }
    while(!s.empty()){
        int num=s.top();
        q.push(num);
        s.pop();
    }
    for(int i=0; i<(size-k); i++){
        int n=q.front();
        q.pop();
        q.push(n);
    }
    return q;
} //SC:O(K), TC:O(N+K)

//***************************tough*****************************
//https://practice.geeksforgeeks.org/problems/first-non-repeating-character-in-a-stream1216/1
//First non-repeating character in a stream
class Solution{
	public:
		string FirstNonRepeating(string A){
		    int n=A.length();
		    string ans="";
		    unordered_map<char, int> m; //we can also use a 26 size array.
		    //for(int i=0; i<26; i++) m['a' + i]=0;
		    queue<char> q;
		    for(int i=0; i<n; i++){
		        q.push(A[i]);
		        m[A[i]]++;
		        if(m[q.front()] == 1) ans=ans+q.front();
		        else{
		            while((m[q.front()] > 1) && (!q.empty())) q.pop();
		            if(m[q.front()] == 1) ans=ans+q.front();
		            else ans=ans+'#';
		        }
		    }
		    return ans;
		}
}; // 1111/1115 test-cases passed, gave TLE after that :-(

class Solution{
	public:
	string FirstNonRepeating(string A){
	    string ans = "";
	    int n = A.length();
	    vector<int> record(26, 0);
	    queue<char> q;
	    for(int i=0; i<n; i++){
	        if(!q.empty() and A[i] == q.front()){
	            q.pop();
	            record[A[i] - 'a']--;
	        }
	        else{
	            if(record[A[i] - 'a'] == 0){
    	            q.push(A[i]);
    	            record[A[i] - 'a']++;
	            }
	            else record[A[i] - 'a']++;
	        }
	        if(q.empty()) ans.push_back('#');
	        else{
	            while(record[q.front() - 'a'] > 1) q.pop();
	            if(q.empty()) ans.push_back('#');
	            else ans.push_back(q.front());
	        }
	    }
	    return ans;
	}
}; //correct code according to me.

class Solution{
	public:
	string FirstNonRepeating(string A){
	    string ans = "";
	    int size = A.length(), i = 0;
	    unordered_map<char, int> m;
	    queue<char> q;
	    while(i < size){
	        char ch = A[i];
	        m[ch] += 1;
	        if(m[ch] == 1) q.push(ch);
	        while(!q.empty() and m[q.front()] > 1) q.pop();
	        if(q.empty()) ans += '#';
	        else ans += q.front();
	        i++;
	    }
	    return ans;
	}
}; //the answer that was provided in video, with exact same logic

//Q) Circular tour:
//https://www.geeksforgeeks.org/problems/circular-tour-1587115620/1
//approach 1: Brute force, no need to tell

//approach 2: using queue
//The structure of petrolPump is 
struct petrolPump{
    int petrol;
    int distance;
};
class Solution{
    public:
    int tour(petrolPump p[], int n){
        vector<int> fuel;
        vector<int> dist;
        for(int i=0; i<n; i++){
            fuel.push_back(p[i].petrol);
            dist.push_back(p[i].distance);
        }
        queue<pair<int, int>> q;
        int value = 0, operations = 1, i = 0;
        q.push(make_pair(fuel[0], dist[0]));
        while(true){
            value += (fuel[i] - dist[i]);
            if(value < 0){
                while(value < 0){
                    value -= (q.front().first - q.front().second);
                    q.pop();
                }
            }
            else{
                if(q.size() == n){
                    if(i == n-1) return 0;
                    return i+1;
                }
            }
            if(i == n-1) i = 0;
            else i++;
            q.push(make_pair(fuel[i], dist[i]));
            operations++;
            if(operations == (2*n)) return -1;
        }
        return -1;
    }
};

//approach 3: one of the most optimal approach: 2 ptr approach: code is self explanatory
class Solution{
    public:
    int tour(petrolPump p[], int n){
        vector<pair<int, int>> v(n);
        for(int i=0; i<n; i++) v[i] = make_pair(p[i].petrol, p[i].distance);
        int start = 0, end = 0, balance = 0;
        while(true){
            balance += (v[end].first - v[end].second);
            if(balance < 0){
                if(end < start) return -1;
                else start = end + 1;
                if(start >= n) return -1;
                end = start;
                balance = 0;
            }
            else{
                if(end == n-1) end = 0;
                else end++;
                if(start == end) return start;
            }
        }
        return -1;
    }
};

//approach 4: most optimal and space optimized approach: we want to traverse every block only once.
class Solution{
    public:
    int tour(petrolPump p[], int n){
        int deficit = 0;
        int balance = 0;
        int start = 0;
        for(int i=0; i<n; i++ ) {
            balance += p[i].petrol - p[i].distance;
            if(balance < 0){
                deficit += balance;
                start = i+1;
                balance = 0;
            }
        }
        if(deficit + balance >=0) return start;
        else return -1;
    }
}

//Q) Interleave the First Half of the Queue with Second Half
//https://www.geeksforgeeks.org/problems/interleave-the-first-half-of-the-queue-with-second-half/1
//approach 1: make a vector ans of size N. Initialize ptr even with 0, and for the first half, do ans[even] = q.front(), then q.pop(), then even+=2.
//Similarly for the second half.
class Solution{
    public:
    vector<int> rearrangeQueue(queue<int> &q){
        int n = q.size();
        vector<int> ans(n);
        int i=0, even=0, odd=1;
        while(i < n/2){
            ans[even] = q.front();
            q.pop();
            even += 2;
            i++;
        }
        while(i < n){
            ans[odd] = q.front();
            q.pop();
            odd += 2;
            i++;
        }
        return ans;
    }
};

//approach 2: make Queue q1 consisting of first N/2 elements, and q2 consisting of next N/2 elements. Then, pop an element from q1, and push it into ans, then pop
//an element from q2 and push it into ans, and repeat the process.

//approach 3.1: using stacks: push 1st N/2 elements into stack, then reverse the stack, then alternatively push an element from stack into ans, then push an element from queue into ans.
class Solution{
    private:
    stack<int> reverse(stack<int> s){
        stack<int> ref;
        while(!s.empty()){
            ref.push(s.top());
            s.pop();
        }
        return ref;
    }
    public:
    vector<int> rearrangeQueue(queue<int> &q){
        int n = q.size();
        vector<int> ans(n);
        stack<int> s;
        for(int i=0; i<n/2; i++){
            s.push(q.front());
            q.pop();
        }
        stack<int> ref = reverse(s);
        bool st = true;
        for(int i=0; i<n; i++){
            if(st){
                ans[i] = ref.top();
                ref.pop();
                st = false;
            }
            else{
                ans[i] = q.front();
                q.pop();
                st = true;
            }
        }
        return ans;
    }
};

//another bogus approach was explained in video

//Q) Sum of minimum and maximum elements of all subarrays of size k
//explanation: https://www.geeksforgeeks.org/sum-minimum-maximum-elements-subarrays-size-k/
//https://www.naukri.com/code360/problems/sum-of-minimum-and-maximum-elements-of-all-subarrays-of-size-k_1171047
//approach 1: Brute force: No need to specify

//approach 2: using set<int>. In we store every element of every window in set, and pulll out the 1st 7 last element of the set, as everything is stored in sorted manner
//TC: O(N-K)*O(logN)*O(logN), SC: O(K)
#include<bits/stdc++.h>
long long sumOfMaxAndMin(vector<int> &nums, int n, int k){
    long long ans = 0, i = 0, j = k;
    set<int> s;
    for(int i=0; i<k; i++) s.insert(nums[i]);
    ans += (*(s.begin()) + *(--s.end()));
    while(j < n){
        s.insert(nums[j]);
        set<int> :: iterator it = s.find(nums[i]);
        s.erase(it);
        ans += (*(s.begin()) + *(--s.end()));
        i++; j++;
    }
    return ans;
}
//Although this code is absolutely correct, this gave runtime error because of the nature of set<int>, and not because of any logical issue.

//approach 3: using set: written by me after thinking for 4 hours.
//making use of the property that a set stores everything in ascending order. 1st we made a vector<pair<int, int>> that stores element of nums along with its index.
//Doing this would help in erasing the element from the set. Then, we made a set<pair<int, int>> and inserted the first k elements into it.
//mini stores the index of the smallest element of window, and maxi stores the index of largest element of the window.
//So, the first element of the set will always store the smallest element of the window, and the last element of set will always store the largest element of the window.
//Then, in every iteration, we insert the next element, and pop out the first element of the last window, and update, mini, maxi and ans.
long long sumOfMaxAndMin(vector<int> &nums, int n, int k){
    long long ans = 0;
    vector<pair<int, int>> v;
    for(int i=0; i<n; i++) v.push_back(make_pair(nums[i], i));
    int start = 0, end = k-1, mini = -1, maxi = -1;
    set<pair<int, int>> s;
    for(int i=0; i<k; i++) s.insert(v[i]);
    set<pair<int, int>> :: iterator it = s.begin();
    mini = (*it).second;
    it = s.end();
    it--;
    maxi = (*it).second;
    ans += (nums[mini] + nums[maxi]);
    set<pair<int, int>> :: iterator it2;
    int index = k, index_to_erase = index - k;
    while(index < n){
        s.insert(v[index]);
        it2 = s.find(make_pair(nums[index_to_erase], index_to_erase));
        s.erase(it2);
        it = s.begin();
        mini = (*it).second;
        it = s.end();
        it--;
        maxi = (*it).second;
        ans += (nums[mini] + nums[maxi]);
        index++;
        index_to_erase++;
    }
    return ans;
}

//approach 4: using deques:
int solve(int arr[], int n, int k) {
    deque<int> maxi(k);
    deque<int> mini(k);
    //Addition of first k size window
    for(int i=0; i<k; i++) {
        while(!maxi.empty() && arr[maxi.back()] <= arr[i]) maxi.pop_back();
        while(!mini.empty() && arr[mini.back()] >= arr[i]) mini.pop_back();
        maxi.push_back(i);
        mini.push_back(i);
    }
    int ans = 0;
    for(int i=k; i<n; i++) {
        ans += arr[maxi.front()] + arr[mini.front()];
        //next window
        //removal
        while(!maxi.empty() && i - maxi.front() >=k) maxi.pop_front();
        while(!mini.empty() && i - mini. front() >=k) mini.pop_front();
        //addition
        while(!maxi.empty() && arr[maxi.back()] <= arr[i]) maxi.pop_back();
        while(!mini.empty() && arr[mini.back() >= arr[i]]) mini.pop_back();
        maxi.push_back(i);
        mini.push_back(i);
    }
    ans += arr[maxi.front()] + arr[mini.front()]; //make sure to consider last window:
    return ans;
}
int main(){
    return 0;
}