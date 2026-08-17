#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/number-of-ways-to-arrive-at-destination/1
class Solution {
    public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n);
        for(int i=0; i<roads.size(); i++){
            int u = roads[i][0], v = roads[i][1], t = roads[i][2];
            adj[u].push_back({v, t});
            adj[v].push_back({u, t});
        }
        int ans = 0, least_distance = INT_MAX;
        vector<int> dist(n, INT_MAX);
        dist[0] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, 0});
        while(!pq.empty()){
            int dis = pq.top().first, node = pq.top().second;
            pq.pop();
            if(node == n-1 and dis == least_distance) ans++;
            for(auto i : adj[node]){
                int neighbour = i.first, w = i.second;
                if(dis + w <= dist[neighbour]){
                    if(neighbour == n-1){
                        ans = 0;
                        least_distance = dis + w;
                    }
                    dist[neighbour] = dis + w;
                    pq.push({dist[neighbour], neighbour});
                }
            }
        }
        return ans;
    }
}; //BFS code written by me but gave TLE after 14/18 TCs.

int mod = 1000000007;
class Solution {
    public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n);
        for(int i=0; i<roads.size(); i++){
            int u = roads[i][0], v = roads[i][1], t = roads[i][2];
            adj[u].push_back({v, t});
            adj[v].push_back({u, t});
        }
        int ans = 0, least_distance = INT_MAX;
        vector<int> dist(n, INT_MAX);
        dist[0] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, 0});
        while(!pq.empty()){
            int dis = pq.top().first, node = pq.top().second;
            pq.pop();
            // if(node == n-1 and dis == least_distance) ans++;
            for(auto i : adj[node]){
                int neighbour = i.first, w = i.second;
                if(dis + w < dist[neighbour]){
                    // if(neighbour == n-1){
                    //     ans = 0;
                    //     least_distance = dis + w;
                    // }
                    dist[neighbour] = dis + w;
                    pq.push({dist[neighbour], neighbour});
                }
            }
        }
        vector<int> ways(n, 0);
        ways[0] = 1;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq2;
        pq2.push({0, 0});
        while(!pq.empty()){
            int dis = pq2.top().first, node = pq2.top().second;
            pq2.pop();
            for(auto i : adj[node]){
                int neighbour = i.first, w = i.second;
                if(dis + w == dist[neighbour]){
                    ways[neighbour] += ways[node];
                    pq2.push({dist[neighbour], neighbour});
                }
            }
        }
        for(auto i : adj[n-1]) ans += ways[i.first];
        return ans;
    }
}; //written by me but gave wrong answers.

#define ll long long
class Solution {
    public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<ll, ll>>> adj(n);
        for(int i=0; i<roads.size(); i++){
            ll u = roads[i][0], v = roads[i][1], t = roads[i][2];
            adj[u].push_back({v, t});
            adj[v].push_back({u, t});
        }
        vector<ll> dist(n, INT_MAX);
        dist[0] = 0;
        vector<ll> ways(n, 0);
        ways[0] = 1;
        priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> pq;
        pq.push({0, 0});
        while(!pq.empty()){
            ll dis = pq.top().first, node = pq.top().second;
            pq.pop();
            for(auto i : adj[node]){
                ll neighbour = i.first, w = i.second;
                if(dis + w < dist[neighbour]){
                    dist[neighbour] = dis + w;
                    ways[neighbour] = ways[node];
                    pq.push({dist[neighbour], neighbour});
                }
                else if(dist[neighbour] == dis + w){
                    ways[neighbour] += ways[node];
                }
            }
        }
        return ways[n-1];
    }
}; //approach explained in video and accepted

int main(){
    return 0;
}