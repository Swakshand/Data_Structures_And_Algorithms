#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.geeksforgeeks.org/problems/cheapest-flights-within-k-stops/1
//Must watch complete solution video of this.
class Solution{
    public:
    int CheapestFLight(int n, vector<vector<int>>& flights, int src, int dst, int K){
        vector<vector<pair<int, int>>> adj(n);
        for(int i=0; i<flights.size(); i++){
            int u = flights[i][0], v = flights[i][1], p = flights[i][2];
            adj[u].push_back({v, p});
        }
        int ans = INT_MAX;
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
        pq.push({0, 0, src});
        while(!pq.empty()){
            int dis = pq.top()[0];
            int stops = pq.top()[1];
            int node = pq.top()[2];
            pq.pop();
            if(stops <= K+1){
                if(node == dst) ans = min(ans, dis);
                else{
                    for(auto i : adj[node]){
                        int neighbour = i.first, w = i.second;
                        pq.push({dis + w, stops + 1, neighbour});
                    }
                }
            }
        }
        if(ans == INT_MAX) return -1;
        return ans; 
    }
}; //written by me but gave TLE!

//solution explained in the video. Almost same solution, just we push into q in format {stops, node, dist.}. We make stops as our priority.
class Solution{
public:
    int CheapestFLight(int n, vector<vector<int>> &flights, int src, int dst, int K){
        // Create the adjacency list to depict airports and flights in
        // the form of a graph.
        vector<pair<int, int>> adj[n];
        for (auto it : flights){
            adj[it[0]].push_back({it[1], it[2]});
        }
        // Create a queue which stores the node and their distances from the
        // source in the form of {stops, {node, dist}} with ‘stops’ indicating 
        // the no. of nodes between src and current node.
        queue<pair<int, pair<int, int>>> q;
        q.push({0, {src, 0}});
        // Distance array to store the updated distances from the source.
        vector<int> dist(n, 1e9);
        dist[src] = 0;
        // Iterate through the graph using a queue like in Dijkstra with 
        // popping out the element with min stops first.
        while (!q.empty()){
            auto it = q.front();
            q.pop();
            int stops = it.first;
            int node = it.second.first;
            int cost = it.second.second;
            // We stop the process as soon as the limit for the stops reaches.
            if (stops > K) continue;
            for (auto iter : adj[node]){
                int adjNode = iter.first;
                int edW = iter.second;
                // We only update the queue if the new calculated dist is
                // less than the prev and the stops are also within limits.
                if (cost + edW < dist[adjNode] && stops <= K){
                    dist[adjNode] = cost + edW;
                    q.push({stops + 1, {adjNode, cost + edW}});
                }
            }
        }
        // If the destination node is unreachable return ‘-1’
        // else return the calculated dist from src to dst.
        if(dist[dst] == 1e9) return -1;
        return dist[dst];
    }
};

int main(){
    return 0;
}