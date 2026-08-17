#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//There is a cycle in the graph only if there is a back edge(back edge is an edge that connects a vertex to another vertex that is discovered before it's parent) present in the graph.
//https://www.codingninjas.com/studio/problems/cycle-detection-in-undirected-graph_1062670?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
bool bfsTraversal(int n, unordered_map<int, int>& parent, unordered_map<int, vector<int>>& adj){
    unordered_map<int, bool> m;
    deque<int> d;
    for(int i=1; i<=n; i++){
        if(m[i]==false){
            d.push_back(i);
            m[i]=true;
            while(!d.empty()){
                int frontnode=d.front();
                d.pop_front();
                for(int j=0; j<adj[frontnode].size(); j++){
                    int neighbour=adj[frontnode][j];
                    if(parent[neighbour]==-1) parent[neighbour]=frontnode;
                    if(m[neighbour]==true and parent[frontnode] != neighbour) return true;
                    if(m[neighbour]==false){
                        d.push_back(neighbour);
                        m[neighbour]=true;
                    }
                }
            }
        }
    }
    return false;
}
string cycleDetection (vector<vector<int>>& edges, int n, int m){
    string yes="Yes", no="No";
    unordered_map<int, vector<int>> adjlist;
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adjlist[u].push_back(v);
        adjlist[v].push_back(u);
    }
    unordered_map<int, int> parent;
    for(int i=1; i<=n; i++) parent[i]=-1;
    bool ans=bfsTraversal(n,parent,adjlist);
    if(ans) return yes;
    return no;
} //not an intuitive code(but an imp algo). We used the same bfs code. TC:O(N)


bool iscyclicDFS(int node, int parent, unordered_map<int, bool>& visited, unordered_map<int, vector<int>>& adj){
    visited[node]=true;
    for(auto neighbour : adj[node]){
        if(visited[neighbour]==false){
            bool cycledetected = iscyclicDFS(neighbour, node, visited, adj);
            if(cycledetected) return true;
        }
        else if(neighbour != parent) return true;
    }
    return false;
}
string cycleDetection (vector<vector<int>>& edges, int n, int m){
    string yes="Yes", no="No";
    unordered_map<int, vector<int>> adj;
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    unordered_map<int, bool> visited;
    for(int i=0; i<n; i++){
        if(visited[i]==false){
            bool ans=iscyclicDFS(i,-1,visited,adj);
            if(ans) return yes;
        }
    }
    return no;
} //TC: Same: O(N)

string cycleDetection(vector<vector<int>>& edges, int n, int m){
    unordered_map<int, vector<int>> adj;
    for(int i=0; i<m; i++){
        int u=edges[i][0];
        int v=edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    unordered_map<int, bool> mp;
    deque<pair<int, int>> d;
    for(int i=1; i<=n; i++){
        if(mp[i]==false){
            d.push_back({i,0});
            mp[i]=true;
            while(!d.empty()){
                int frontnode=d.front().first;
                int parent=d.front().second;
                d.pop_front();
                for(int j=0; j<adj[frontnode].size(); j++){
                    int neighbour=adj[frontnode][j];
                    if(mp[neighbour]==true and neighbour!=parent) return "Yes";
                    if(mp[neighbour]==false){
                        d.push_back({neighbour, frontnode});
                        mp[neighbour]=true;
                    }
                }
            }
        }
    }
    return "No";
} //best possible code written by me using BFS

//We can also use a set DS. Push every unvisited node into the set, as check before if that node was already present in the set or not. If present->return true.
//as demonstrated in vid-89 question

//both BFS and DFS are slow approaches. the union-find algo(fast approach is):
// In this approach, we will use the union-find algorithm to find the cycle in the undirected graph. 

// The main idea behind using this algorithm is that if we have two subsets that are already connected through an edge,
// and if they get connected by another edge then they form a cycle.

// The union-find algorithm is an algorithm that performs two useful operations on a disjoint-set data structure:
// Find: Determine which subset a particular element is in. This can be used for determining if two elements are in the same subset.
// Union: Join two subsets into a single subset.

// We will iterate through all edges and whenever we find two vertices with the same parent we return “Yes”.
// Here is the algorithm:

// We initialise two arrays ‘PARENT’ and ‘RANK’ to keep track of the parent and rank of the subsets.
// Here rank denotes the depth of the tree (subset).
// Now we will iterate through all edges of the graph:
// Find the parent of both vertices (say ‘PARENT1’ and ‘PARENT2’).
// If ‘PARENT1’ == ‘PARENT2’
// Return “Yes”. Here, ‘PARENT1’ == ‘PARENT2’ represents that both subsets are initially connected and now we have
// another edge connecting them. Hence a cycle exists.
// Else If ‘PARENT1’ != ‘PARENT2’
// Union both subsets into a single set. We are doing this because we have two subsets and an edge connecting them.
// Now both subsets combine and become a single subset.
// Finally, return “No”.

// Time Complexity
// O(M * logN), where ‘N’ is the number of vertices and ‘M’ is the number of edges in the graph.
// In the worst case, we are calling ‘FIND_PARENT’ function M times and the maximum height of any subset can be log(N).
// Hence, the time complexity is O(M * logN).

// Space Complexity
// O(N), where ‘N’ is the number of vertices in the graph.
// We are using extra arrays ‘PARENT’ and ‘RANK’ each of size N to keep track of the parent and rank of the subsets. Hence, the space complexity is O(N). 
int findparent(int i, vector<int>& parent){
    if(i == parent[i]) return i;
    return parent[i] = findparent (parent[i], parent);
}
string cycleDetection (vector<vector<int>>& edges, int n, int m){
    vector<int> parent(n + 1, 0);
    vector<int> rank(n + 1, 0);
    for (int i = 1; i <= n; i++){
        rank[i] = 1;
        parent[i] = i;
    }
    for (vector<int>& ar : edges){
        int u = ar[0];
        int v = ar[1];
        int p1 = findparent (u, parent);
        int p2 = findparent (v, parent);

        if (p1 != p2){
            if (rank[p1] < rank[p2]) parent[p1] = p2;
            else if (rank[p1] > rank[p1]) parent[p2] = p1;
            else{
                parent[p1] = p2;
                rank[p2]++;
            }
        }
        else return "Yes";
    }
    return "No";
}
int main(){
    return 0;
}