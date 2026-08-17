#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Q) N meetings in 1 room
//https://www.geeksforgeeks.org/problems/n-meetings-in-one-room-1587115620/1
//approach 1: sort using starting time:
class Solution{
    public:
    int maxMeetings(int n, int start[], int end[]){
        vector<pair<int, int>> meetings;
        for(int i=0; i<n; i++) meetings.push_back({start[i], end[i]});
        sort(meetings.begin(), meetings.end());
        vector<pair<int, int>> ans;
        ans.push_back(meetings[0]);
        for(int i=1; i<n; i++){
            int s = meetings[i].first, e = meetings[i].second;
            if(e < ans.back().second){
                ans.pop_back();
                ans.push_back(meetings[i]);
            }
            if(s > ans.back().second) ans.push_back(meetings[i]);
        }
        return ans.size();
    }
}; //ans written by me and accepted. TC: O(NlogN) and SC: O(N)

//approach 2: sort using ending time(much easier and faster)
class Solution{
    public:
    int maxMeetings(int n, int start[], int end[]){
        vector<pair<int, int>> meetings;
        for(int i=0; i<n; i++) meetings.push_back({end[i], start[i]});
        sort(meetings.begin(), meetings.end());
        pair<int, int> recent_meeting = meetings[0];
        int ans = 1;
        for(int i=1; i<n; i++){
            int s = recent_meeting.second, e = recent_meeting.first;
            if(meetings[i].second > e){
                ans++;
                recent_meeting = meetings[i];
            }
        }
        return ans;
    }
};

//Q) Maximum meetings in 1 room
//https://www.geeksforgeeks.org/problems/maximum-meetings-in-one-room/1
class Solution{
    public:
    vector<int> maxMeetings(int N, vector<int>& S, vector<int>& F){
        vector<pair<pair<int, int>, int>> meetings;
        for(int i=0; i<N; i++) meetings.push_back({{S[i], F[i]}, i + 1});
        sort(meetings.begin(), meetings.end());
        vector<pair<pair<int, int>, int>> ans;
        ans.push_back(meetings[0]);
        for(int i=1; i<N; i++){
            int s = meetings[i].first.first, e = meetings[i].first.second;
            if(e < ans.back().first.second){
                ans.pop_back();
                ans.push_back(meetings[i]);
            }
            if(s > ans.back().first.second) ans.push_back(meetings[i]);
        }
        vector<int> result;
        for(int i=0; i<ans.size(); i++) result.push_back(ans[i].second);
        sort(result.begin(), result.end());
        return result;
    }
}; //just used code of above question.

//another way to write:
class Solution{
    private:
    static bool cmp(vector<int> a, vector<int> b){
        return (a[1] < b[1]);
    }
    public:
    vector<int> maxMeetings(int N, vector<int>& S, vector<int>& F){
        vector<vector<int>> meetings;
        for(int i=0; i<N; i++) meetings.push_back({S[i], F[i], i + 1});
        sort(meetings.begin(), meetings.end(), cmp);
        vector<vector<int>> ans;
        ans.push_back(meetings[0]);
        for(int i=1; i<N; i++){
            int s = meetings[i][0], e = meetings[i][1];
            if(e < ans.back()[0]){
                ans.pop_back();
                ans.push_back(meetings[i]);
            }
            if(s > ans.back()[1]) ans.push_back(meetings[i]);
        }
        vector<int> result;
        for(int i=0; i<ans.size(); i++) result.push_back(ans[i][2]);
        sort(result.begin(), result.end());
        return result;
    }
}; //But gave TLE after 1112/1115 TCs!

//Activity Selection Problem
//https://www.geeksforgeeks.org/problems/activity-selection-1587115620/1
class Solution{
    public:
    int activitySelection(vector<int> start, vector<int> end, int n){
        vector<pair<int, int>> act;
        for(int i=0; i<n; i++) act.push_back({end[i], start[i]});
        sort(act.begin(), act.end());
        int ans = 1;
        pair<int, int> recent = act[0];
        for(int i=1; i<n; i++){
            if(act[i].second > recent.first){
                ans++;
                recent = act[i];
            }
        }
        return ans;
    }
};

//Q) Shop in Candy Store
//https://www.geeksforgeeks.org/problems/shop-in-candy-store1145/1
class Solution{
    public:
    vector<int> candyStore(int candies[], int N, int K){
        vector<int> ans;
        sort(candies, candies + N);
        int min = 0, max = 0, i = 0, j = N;
        while(i < j){
            min += candies[i];
            i++;
            j -= K;
        }
        i = N - 1; j = -1;
        while(i > j){
            max += candies[i];
            i--;
            j += K;
        }
        ans.push_back(min);
        ans.push_back(max);
        return ans;
    }
}; //Accepted

//Q) Check if it is possible to survive on Island
//https://www.geeksforgeeks.org/problems/check-if-it-is-possible-to-survive-on-island4922/1
class Solution{
    public:
    int minimumDays(int S, int N, int M){
        if(M > N) return -1;
        if(S >= 7 and (7*M) > (6*N)) return -1;
        int s = 0, e = S;
        int ans = (S*M)/N;
        if((S*M) % N == 0) return ans;
        return ans + 1;
    }
}; //Best possible solution

class Solution{
    private:
    bool isPossible(int S, int N, int M, int mid){
        if((mid*N) >= (S*M)) return true;
        return false;
    }
    public:
    int minimumDays(int S, int N, int M){
        if(M > N) return -1;
        if(S >= 7 and (7*M) > (6*N)) return -1;
        int s = 0, e = S;
        int ans = -1;
        while(s <= e){
            int mid = (s + e)/2;
            if(isPossible(S, N, M, mid)){ans = mid; e = mid - 1;}
            else s = mid + 1;
        }
        return ans;
    }
}; //Used Binary Search& Accepted!

//Q) Chocolate Distribution Problem
//https://www.geeksforgeeks.org/problems/chocolate-distribution-problem3825/1
class Solution{
    public:
    long long findMinDiff(vector<long long> a, long long n, long long m){
        sort(a.begin(), a.end());
        long long ans = INT_MAX, i = 0, j = m - 1;
        while(j < n){
            ans = min(ans, a[j] - a[i]);
            i++; j++;
        }
        return ans;
    }   
};

//Q) Minimum Cost of ropes (Already solved in Heaps)
//https://www.geeksforgeeks.org/problems/minimum-cost-of-ropes-1587115620/1

//Q) Huffman Encoding
//https://www.geeksforgeeks.org/problems/huffman-encoding3345/1
class node{
    public:
    int data;
    node* left;
    node* right;
    
    node(int d){
        this->data = d;
        this->left = NULL;
        this->right = NULL;
    }
};
class cmp{
    public:
    bool operator()(node* a, node* b){
        return a->data > b->data;
    }
};
void traverse(node* root, string s, vector<string>& ans){
    if(root->left == NULL and root->right == NULL){
        ans.push_back(s);
        return;
    }
    if(root->left != NULL){
        s.push_back('0');
        traverse(root->left, s, ans);
        s.pop_back();
    }
    if(root->right != NULL){
        s.push_back('1');
        traverse(root->right, s, ans);
        s.pop_back();
    }
}
class Solution{
	public:
	vector<string> huffmanCodes(string S, vector<int> f, int N){
	    vector<string> ans;
	    priority_queue<node*, vector<node*>, cmp> pq;
	    for(int i=0; i<N; i++){
	        node* temp = new node(f[i]);
	        pq.push(temp);
	    }
	    while(pq.size() > 1){
	        node* lefty = pq.top();
	        pq.pop();
	        node* righty = pq.top();
	        pq.pop();
	        node* newnode = new node(lefty->data + righty->data);
	        newnode->left = lefty;
	        newnode->right = righty;
	        pq.push(newnode);
	    }
	    node* root = pq.top();
	    string s = "";
	    traverse(root, s, ans);
	    return ans;
	}
};

//Q) Fractional Knapsack
//https://www.geeksforgeeks.org/problems/fractional-knapsack-1587115620/1
struct Item{
    int value;
    int weight;
};
class Solution{
    public:
    double fractionalKnapsack(int w, Item arr[], int n){
        vector<pair<double, int>> store;
        for(int i=0; i<n; i++) store.push_back({double(1.0 * arr[i].value / arr[i].weight), arr[i].weight});
        sort(store.begin(), store.end());
        double ans = 0;
        int i = n - 1;
        while(w > 0 and store[i].second <= w and i >= 0){
            ans += (store[i].first * store[i].second);
            w -= store[i].second;
            i--;
        }
        if(i != -1 and w != 0) ans += (store[i].first * w);
        return ans;
    }
};

//Q) Job sequencing problem: https://www.geeksforgeeks.org/problems/job-sequencing-problem-1587115620/1
struct Job { 
    int id;	// Job Id 
    int dead; // Deadline of job 
    int profit; // Profit if job is over before or on deadline 
};
// class Solution{
//     public:
//     vector<int> JobScheduling(Job arr[], int n){
//         int jobsdone = 0, maxprft = 0, max_dead = -1;
//         vector<pair<int, int>> v;
//         for(int i=0; i<n; i++){
//             v.push_back(make_pair(arr[i].profit, arr[i].dead));
//             if(arr[i].dead > max_dead) max_dead = arr[i].dead;
//         }
//         sort(v.rbegin(), v.rend());
//         vector<bool> d(max_dead + 1, 0);
//         for(int i=0; i<n; i++){
//             for(int j=v[i].second; j>0; j--){
//                 if(d[j] == 0){
//                     jobsdone++;
//                     maxprft += v[i].first;
//                     d[j] = 1;
//                     break;
//                 }
//             }
//         }
//         return {jobsdone, maxprft};
//     } 
// }; //exact same logic, but gave TLE.
class Solution{
    public:
    static bool cmp(Job a, Job b){
        return (a.profit > b.profit);
    }
    vector<int> JobScheduling(Job arr[], int n){
        sort(arr, arr+n, cmp);
        int maxiDeadline = INT_MIN;
        for(int i=0; i<n; i++){
            maxiDeadline = max(maxiDeadline, arr[i].dead);
        }
        vector<int> schedule(maxiDeadline+1, -1);
        int count = 0;
        int maxProfit = 0;
        for(int i=0; i<n; i++){
            int currProfit = arr[i].profit;
            int currJobID = arr[i].id;
            int currDead = arr[i].dead;
            for(int k=currDead; k>0; k--){
                if(schedule[k] == -1){
                    count++;
                    maxProfit += currProfit;
                    schedule[k] = currJobID;
                    break;
                }
            }
        }
        vector<int> ans;
        ans.push_back(count);
        ans.push_back(maxProfit);
        return ans;
    }
};

int main(){
    return 0;
}