#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//Dijkstra's algorithm can be used shortest dist. bw 2 nodes in both directed and undirected graph
//Drawback: Dijkstra's algo will not work in case of negative directed edges, because in this case we will be stuck in infinite loop
//To learn Greedy approach to Dijkstra's algo, wactch abdul bari video

//Implementation of Dijkstra's algo using Min heap/Priority Queue:
class Solution{
public:
    // Function to find the shortest distance of all the vertices
    // from the source vertex S.
    vector<int> dijkstra(int V, vector<vector<int>> adj[], int S){
        // Create a priority queue for storing the nodes as a pair {dist,node}
        // where dist is the distance from source to the node. 
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        // Initialising distTo list with a large number to
        // indicate the nodes are unvisited initially.
        // This list contains distance from source to the nodes.
        vector<int> distTo(V, INT_MAX);
        // Source initialised with dist=0.
        distTo[S] = 0;
        pq.push({0, S});
        // Now, pop the minimum distance node first from the min-heap
        // and traverse for all its adjacent nodes.
        while (!pq.empty()){
            int node = pq.top().second;
            int dis = pq.top().first;
            pq.pop();
            // Check for all adjacent nodes of the popped out
            // element whether the prev dist is larger than current or not.
            for (auto it : adj[node]){
                int v = it[0];
                int w = it[1];
                if (dis + w < distTo[v]){
                    distTo[v] = dis + w;
                    // If current distance is smaller,
                    // push it into the queue.
                    pq.push({dis + w, v});
                }
            }
        }
        return distTo;
    } //TC: O(E*logN), where E: no. of edges & N: no. of nodes
    //we used priority queue, as we wanted min. distance at first
};
//set also stores smallest value at the top, and everything in ascending order
//Set Implementation:
//https://www.codingninjas.com/studio/problems/dijkstra-s-shortest-path_920469?leftPanelTab=0
vector<int> dijkstra(vector<vector<int>>& vec, int vertices, int edges, int source){
    unordered_map<int, list<pair<int, int>>> adj;
    for(int i=0; i<edges; i++){
        int u=vec[i][0];
        int v=vec[i][1];
        adj[u].push_back(make_pair(v, vec[i][2]));
        adj[v].push_back(make_pair(u, vec[i][2]));
    }
    vector<int> ans(vertices, INT_MAX);
    ans[source]=0;
    set<pair<int, int>> s;
    s.insert(make_pair(0, source));
    while(!s.empty()){
        pair<int, int> front=*(s.begin());
        int distance=front.first;
        int node=front.second;
        s.erase(front);
        for(auto j : adj[node]){
            int edgeweight=j.second;
            int neighbour=j.first;
            if(distance + edgeweight < ans[neighbour]){
                if(ans[neighbour] != INT_MAX){
                    s.erase({ans[neighbour], neighbour});
                }
                ans[neighbour]=distance + edgeweight;
                s.insert(make_pair(ans[neighbour], neighbour));
            }
        }
        // //another approach for the above for loop
        // for(auto neighbour : adj [node]){
        //     if(distance + neighbour.second < ans[neighbour.first]){
        //         auto record = s.find(make_pair(ans[neighbour.first], neighbour.first));
        //         if (record != s.end()) s.erase(record);
        //         ans[neighbour.first] = distance + neighbour.second;
        //         s.insert(make_pair(ans[neighbour.first], neighbour.first));
        //     }
        // }
    }
    return ans;
} //TC: O(ElogV) ans SC: linear

//For Greedy implementation, watch video of abdul bari(the above implementation is also greedy implementation)
//This algo can also be implemented by queue, but it would be a bit slow, as things are not ordered in a queue.
int main(){
    return 0;
}