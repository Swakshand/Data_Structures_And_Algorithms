#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/minimum-multiplications-to-reach-end/1
//brute force BFS approach written by me, gave TLE:
class Solution{
    public:
    int minimumMultiplications(vector<int>& arr, int start, int end){
        unordered_set<int> s;
        for(int i=0; i<arr.size(); i++) s.insert(arr[i]);
        queue<pair<int, int>> q;
        q.push({0, start});
        while(!q.empty()){
            int steps = q.front().first, node = q.front().second;
            q.pop();
            if(node == end) return steps;
            for(auto i : s) q.push({steps + 1, (node * i) % 100000});
        }
        return -1;
    }
};

class Solution{
    public:
    int minimumMultiplications(vector<int>& arr, int start, int end){
        if(start == end) return 0;
        queue<pair<int, int>> q;
        vector<int> visited(100000, 0);
        q.push({0, start});
        visited[start] = 1;
        while(!q.empty()){
            int steps = q.front().first, node = q.front().second;
            q.pop();
            for(int i=0; i<arr.size(); i++){
                int num = (node * arr[i]) % 100000;
                if(!visited[num]){
                    if(num == end) return steps + 1;
                    visited[num] = 1;
                    q.push({steps + 1, num});
                }
            }
        }
        return -1;
    }
}; //code written by me using plain BFS and accepted. We dont need to use pq here, and since weight of every edge is 1, so plain BFS will give the shortest path.

class Solution{
public:
    int minimumMultiplications(vector<int> &arr, int start, int end){
        // Create a queue for storing the numbers as a result of multiplication of the numbers in the array and the start number.
        queue<pair<int, int>> q;
        q.push({start, 0});
        // Create a dist array to store the no. of multiplications to reach a particular number from the start number.
        vector<int> dist(100000, 1e9);
        dist[start] = 0;
        int mod = 100000;
        // Multiply the start no. with each of numbers in the arr until we get the end no.
        while (!q.empty()){
            int node = q.front().first;
            int steps = q.front().second;
            q.pop();
            for (auto it : arr){
                int num = (it * node) % mod;
                // If the no. of multiplications are less than before in order to reach a number, we update the dist array.
                if (steps + 1 < dist[num]){
                    dist[num] = steps + 1;
                    // Whenever we reach the end number return the calculated steps
                    if (num == end) return steps + 1;
                    q.push({num, steps + 1});
                }
            }
        }
        return -1;
    }
}; //code explained by striver. Just used dist array inplace of my visited array.

int main(){
    return 0;
}