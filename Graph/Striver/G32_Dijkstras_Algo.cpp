#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Dijkstra's algo can't be applied in graphs having negative weights and cycle that end up having negative weights, ie., negative cycles.
//Dijkstra's algo using priority queue:
class Solution{
    public:
    vector<int> dijkstra(int V, vector<vector<int>> adj[], int S){
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater <pair<int, int>>> pq;
        vector<int> dist(V);
        for(int i=0; i<V; i++) dist[i] = 1e9;
        dist[S] = 0;
        pq.push({0, S});
        while(!pq.empty()){
            int dis = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            for(auto it : adj[node]){
                int edgeWeight = it[1];
                int adjNode = it[0];
                if(dis + edgeWeight < dist[adjNode]){
                    dist[adjNode] = dis + edgeWeight;
                    pq.push({dist[adjNode], adjNode});
                }
            }
        }
        return dist;
    }
}; //Extreme Worst case TC: ElogV, E: no. of edges, V: no. of nodes.

//Dijkstra's algo using a set:
class Solution{
	public:
    vector <int> dijkstra(int V, vector<vector<int>> adj[], int S){
        // Create a set ds for storing the nodes as a pair {dist,node} where dist is the distance from source to the node.
        // set stores the nodes in ascending order of the distances 
        set<pair<int,int>> st; 
        // Initialising dist list with a large number to indicate the nodes are unvisited initially. This list contains distance from source to the nodes.
        vector<int> dist(V, 1e9); 
        st.insert({0, S}); 
        // Source initialised with dist=0
        dist[S] = 0;
        // Now, erase the minimum distance node first from the set and traverse for all its adjacent nodes.
        while(!st.empty()) {
            auto it = *(st.begin()); 
            int node = it.second; 
            int dis = it.first; 
            st.erase(it); 
            // Check for all adjacent nodes of the erased element whether the prev dist is larger than current or not.
            for(auto it : adj[node]) {
                int adjNode = it[0]; 
                int edgW = it[1]; 
                if(dis + edgW < dist[adjNode]) {
                    // erase if it was visited previously at a greater cost.
                    if(dist[adjNode] != 1e9) st.erase({dist[adjNode], adjNode}); 
                    // If current distance is smaller, push it into the queue
                    dist[adjNode] = dis + edgW; 
                    st.insert({dist[adjNode], adjNode}); 
                 }
            }
        }
        // Return the list containing shortest distances from source to all the nodes.
        return dist; 
    }
};

//Must watch vid. 34 for more clarity on why to not use Queue, and how the time complexity is derived.
int main(){
    return 0;
}